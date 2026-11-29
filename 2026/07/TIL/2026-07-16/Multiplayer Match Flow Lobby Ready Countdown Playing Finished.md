# Multiplayer Match Flow: Lobby → Ready → Countdown → Playing → Finished

## 공부하게 된 이유

Authority·Ownership, Replication, RPC, Timer를 각각 정리한 뒤, 이 도구들을 **하나의 경기 상태 머신 안에서 책임별로 배치**해 보려 했다. 처음 구조에는 두 가지 문제가 있었다.

- GameMode와 GameState가 각각 `CurrentState`를 갖고 있는 것처럼 읽혔다.
- 결과 UI를 `GameMode → NetMulticast → 클라이언트`로 보내려 했다.

GameMode는 원격 클라이언트에 존재하지 않고 복제되지도 않는 서버 전용 규칙 객체다. 클라이언트 UI에 무언가를 보내는 RPC Actor로 쓸 수 없다. 그래서 상태의 기준값을 어디에 둘지부터 다시 정했다.

| 클래스 | 책임 |
|---|---|
| GameMode | 서버 전용. 전환 조건, 규칙 판단, 승패 계산 |
| GameState | MatchPhase의 단일 원본. 서버가 바꾸고 모든 클라이언트에 복제 |
| PlayerState | 플레이어별 Ready, 점수 |
| PlayerController | 입력, 개인 UI, Client RPC |

## MatchPhase는 GameState 한 곳에만

```cpp
UENUM(BlueprintType)
enum class EMatchPhase : uint8
{
    Lobby,
    Ready,
    Countdown,
    Playing,
    Finished
};

// GameState
UPROPERTY(ReplicatedUsing = OnRep_MatchPhase)
EMatchPhase MatchPhase = EMatchPhase::Lobby;
```

이 선언은 발췌다. 기본 복제 경로에서는 해당 Actor가 복제되어야 하며, 예제 속성들을 `GetLifetimeReplicatedProps`에서 `Super` 호출 후 `DOREPLIFETIME` 계열 매크로로 등록한다.

GameMode는 상태를 따로 보관하지 않고, 필요할 때 서버의 GameState를 읽고 바꾼다. GameMode는 결정하고, GameState는 저장하고 복제한다.

```cpp
void ADMMatchGameMode::TryStartCountdown()
{
    if (!AreAllPlayersReady())
    {
        return;
    }

    ADMMatchGameState* GS = GetGameState<ADMMatchGameState>();
    if (!GS)
    {
        return;
    }

    GS->SetMatchPhase(EMatchPhase::Countdown); // 서버에서만 호출
    StartCountdownTimer();
}
```

## Ready: 플레이어별 상태는 PlayerState

```text
소유 클라이언트의 Ready 버튼 → PlayerController Server RPC → 서버의 PlayerState.bIsReady 변경
```

```cpp
UFUNCTION(Server, Reliable)
void ServerSetReady(bool bReady);

void ADMPlayerController::ServerSetReady_Implementation(bool bReady)
{
    if (ADMPlayerState* PS = GetPlayerState<ADMPlayerState>())
    {
        PS->SetReady(bReady);
    }
}
```

Ready는 한 플레이어에 속하면서 다른 플레이어도 알아야 하는 값이라 PlayerState가 맞다. GameMode는 서버의 PlayerState들을 보고 전원 Ready를 판단한다.

이 코드는 Ready 판정의 발췌다. 서버가 현재 Phase와 참가 명단·최소 인원을 확인하고, 이미 시작한 카운트다운은 다시 시작하지 않도록 해야 한다. 참가·이탈이나 Travel 이후에는 명단과 시작 조건을 재평가한다.

## Countdown: 남은 시간을 매초 보낼 필요는 없다

남은 시간을 매초 복제하는 대신, 서버가 **끝나는 시각**을 한 번만 복제하면 클라이언트가 남은 시간을 계산할 수 있다.

```cpp
UPROPERTY(Replicated)
double CountdownEndServerTime;

// 클라이언트 UI
const double Remaining = CountdownEndServerTime - GameState->GetServerWorldTimeSeconds();
```

UI가 처음 연결될 때도 현재 상태를 읽어 같은 갱신 경로를 호출한다. 남은 시간을 표시할 때는 0 미만을 잘라내고, Phase와 종료 시각이 같은 경기의 값인지 확인한 뒤 계산한다. 여러 복제 속성의 통지 순서에는 의존하지 않는다.

이 종료 시각 방식은 이후 Don't Melt에서 카운트다운, 쿨다운, 상호작용 진행바에 그대로 썼다.

## Playing: 규칙 검증은 서버가

클라이언트가 GameState를 보고 입력을 막는 것은 사용성을 위한 것일 뿐이다. 실제로 Playing이 아닐 때 피해를 막는 것은 서버 규칙이다.

```cpp
bool ADMMatchGameMode::CanApplyGameplayDamage() const
{
    const ADMMatchGameState* GS = GetGameState<ADMMatchGameState>();
    return GS && GS->GetMatchPhase() == EMatchPhase::Playing;
}
```

## Finished: 결과를 GameMode의 Multicast로 보내지 않는다

```cpp
// 처음 구조
void AMyGameMode::EndMatch()
{
    CurrentState = EMatchState::Finished;
    MulticastShowResults(); // GameMode는 클라이언트에 없으므로 동작하지 않는다
}
```

| 전달할 것 | 방식 |
|---|---|
| 모두가 알아야 하는 경기 결과 | GameState의 복제 Property (`ReplicatedUsing = OnRep_MatchResult`) |
| 한 플레이어만 필요한 개인 결과 | 그 PlayerController의 Client RPC |

GameState 복제를 쓰면 늦게 들어오거나 재접속한 클라이언트도 현재 GameState에 결과가 남아 있는 같은 경기에 연결되면 복제된 결과를 받을 수 있다. Travel로 GameState가 교체되는 경우에는 별도로 저장하고 복원해야 한다.

## 상태와 일회성 사건을 나눈다

"지금 경기가 끝났는가, 누가 이겼는가"는 상태라서 복제 Property로 둔다. 폭죽 FX나 종료 사운드처럼 한 번 재생하면 끝나는 연출은 Multicast나 로컬 반응으로 처리한다. 경기 종료를 Multicast 한 번으로만 표현하면, RPC를 받지 못한 클라이언트는 현재 상태를 복구할 수 없다.

## 전체 흐름

```text
[Ready]     버튼 → Server RPC → PlayerState.Ready 변경 → GameMode가 전원 Ready 판단
[Countdown] GameMode → GameState.MatchPhase = Countdown → 복제 → 클라이언트 UI
[Playing]   GameMode → GameState.MatchPhase = Playing → 서버 규칙 허용
[Finished]  GameMode 승패 계산 → GameState.MatchResult·MatchPhase 설정 → 복제 → OnRep → UI
```

## 정리

- MatchPhase는 GameState 한 곳이 원본이고, 서버가 바꿔 클라이언트에 복제한다.
- GameMode는 상태 사본을 갖지 않고 전환 규칙만 결정한다.
- GameMode는 클라이언트에 없으므로 클라이언트 UI 전달에 쓰지 않는다.
- 경기 전체 결과는 GameState 복제, 개인 결과는 PlayerController Client RPC로 보낸다.

## 관련 문서

- [Client-Server Architecture와 서버 권한](../2026-07-14/Client-Server%20Architecture와%20서버%20권한.md)
- [RPC: Server / Client / NetMulticast](../2026-07-14/RPC%20Server%20Client%20NetMulticast.md)
- [Unreal Gameplay Framework](../2026-07-24/Unreal%20Gameplay%20Framework.md)

## 참고 자료

- [Epic Games - Game Mode and Game State](https://dev.epicgames.com/documentation/unreal-engine/game-mode-and-game-state-in-unreal-engine)
