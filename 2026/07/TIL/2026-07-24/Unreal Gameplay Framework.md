# Unreal Gameplay Framework

## 공부하게 된 이유

[객체 계층](Unreal%20객체%20계층과%20UObject.md)에서 Actor, Pawn, Character, Controller의 타입 관계를 정리했다. Gameplay Framework에서는 타입보다 "이 객체가 어디에 존재하고, 얼마나 오래 살고, 복제되는가"가 더 중요했다. 처음에 적었던 "GameInstance는 게임 전체에 하나", "PlayerController는 사람 또는 AI의 입력"도 틀린 표현이라 고쳤다.

## 네 가지 기준

1. 존재 범위: 서버에 있는가, 클라이언트에 있는가
2. 복제: 상태가 네트워크로 전달되는가
3. 수명: 프로세스, World, 플레이어, Pawn 중 무엇에 묶이는가
4. 책임

## 비교표

| 클래스 | 서버 | 클라이언트 | 복제 | 수명 | 책임 |
|---|---|---|---|---|---|
| `UGameInstance` | O | O | **안 됨** | GameInstance 생성~Shutdown | 맵을 넘어 유지되는 로컬 문맥 |
| `AGameModeBase` | O | X | 대상 아님 | World·경기 | 서버 규칙, 기본 클래스 선택 |
| `AGameStateBase` | O | O | O | World·경기 | 모두가 알아야 하는 경기 상태 |
| `APlayerController` | 모든 플레이어 것 | **자기 것만** | Ownership 중심 | 플레이어 연결 | 사람의 입력, 소유 클라이언트 제어 |
| `APlayerState` | O | 모든 플레이어 것 | O | 플레이어·경기 | 모두가 알아야 하는 플레이어 정보 |
| `APawn` / `ACharacter` | O | Relevant한 클라이언트에 사본 | 가능 | Spawn·Possess | 월드의 조작 대상 |
| `AAIController` | 보통 서버 | 보통 불필요 | 보통 공유 안 함 | AI | AI의 의사결정 |
| `AHUD` / 위젯 | 서버 상태 아님 | 로컬 플레이어 | 대상 아님 | 로컬 | 화면 표현 |

객체가 존재한다는 것과 모든 Property가 자동으로 복제된다는 것은 다르다.

## 클래스별 핵심

- **GameInstance**: 서버와 각 클라이언트가 **각자** 갖고, 복제되지 않는다. 서버 GameInstance에 점수를 넣어도 클라이언트로 가지 않는다. 로컬 설정, 세션 정보처럼 맵을 넘어 유지할 로컬 데이터만 둔다. 자세한 내용은 [ServerTravel과 GameInstance Lifecycle](../2026-07-18/ServerTravel과%20GameInstance%20Lifecycle.md)에 있다.
- **GameMode**: 서버에만 있다. 게임 규칙, 승패, Spawn 규칙, 기본 클래스 선택, 경기 상태 전환 조건을 맡는다. 클라이언트에 보여 줄 상태를 GameMode에만 두면 클라이언트는 접근할 수 없다.
- **GameState**: GameMode가 내린 결정 중 모두가 알아야 하는 현재 상태(MatchPhase, 점수, 남은 시간, PlayerArray)를 보관하고 복제한다.
- **PlayerController**: 사람 플레이어의 의지와 입력을 게임플레이에 연결한다. 클라이언트에는 자기 것만 있으므로 입력, Client RPC, 로컬 HUD, 카메라와 잘 맞는다.
- **AIController**: AI는 PlayerController의 또 다른 사용자가 아니다. `AController` 아래에 `APlayerController`(사람)와 `AAIController`(AI)가 나뉘고, 둘 다 Pawn을 Possess할 수 있지만 의사결정의 출처가 다르다.
- **PlayerState**: 한 플레이어에 대해 다른 머신도 알아야 하는 정보(이름, 점수, 팀, Ready)를 맡는다. PlayerController는 "이 플레이어를 어떻게 조종하는가", PlayerState는 "이 플레이어에 대해 모두가 알아야 할 정보는 무엇인가"다.
- **Pawn / Character**: Controller가 Possess하는 월드의 행위자다. Character는 Capsule, Skeletal Mesh, CharacterMovement를 갖춘 Pawn이다. Pawn이 클라이언트에도 존재한다는 것과 클라이언트가 Pawn 상태에 권한을 갖는다는 것은 다르다.
- **HUD / 위젯**: 서버 규칙이나 복제 상태를 소유하지 않는다. `서버 상태 → GameState·PlayerState·Pawn 복제 → 소유 클라이언트 → HUD`로 받아서 보여 준다.

## 데이터 배치표

| 데이터·로직 | 위치 |
|---|---|
| 경기 승리 조건 | GameMode |
| MatchPhase | GameState |
| 모두가 봐야 하는 점수 | PlayerState |
| 사람의 입력 | PlayerController |
| AI 판단 | AIController |
| 캐릭터 위치·전투 상태 | Pawn·Character 또는 Component |
| 맵을 넘어 유지할 로컬 세션 정보 | GameInstance |
| 로컬 HUD 표시 | HUD / `UUserWidget` |

이 기준은 이후 Don't Melt의 클래스 구조를 정할 때 그대로 썼다. 규칙 판정은 GameMode, 공개 상태는 GameState, 개인 상태는 PlayerState(소유자에게만 복제)에 두었다.

일반적으로 `APlayerState`는 다른 클라이언트에도 복제된다. 특정 값만 소유자에게 보낸다는 설명은 필드별 복제 조건과 소유 연결이 확인된 경우에 해당한다.

## 정리

- Gameplay Framework는 책임뿐 아니라 존재 범위, 복제, 수명을 함께 봐야 한다.
- GameInstance는 서버와 클라이언트마다 따로 있고 복제되지 않는다. 같은 프로세스의 여러 PIE 인스턴스도 각자 생성·종료될 수 있다.
- GameMode는 서버 규칙, GameState는 모두가 알아야 하는 경기 상태다.
- PlayerController는 사람, AIController는 AI의 Controller다.

## 관련 문서

- [GameMode와 Default Class 설정](GameMode와%20Default%20Class%20설정.md)
- [Client-Server Architecture와 서버 권한](../2026-07-14/Client-Server%20Architecture와%20서버%20권한.md)
- [Multiplayer Match Flow](../2026-07-16/Multiplayer%20Match%20Flow%20Lobby%20Ready%20Countdown%20Playing%20Finished.md)

## 참고 자료

- [Epic Games - Gameplay Framework](https://dev.epicgames.com/documentation/en-us/unreal-engine/gameplay-framework-in-unreal-engine)
- [Epic Games - Gameplay Framework Quick Reference](https://dev.epicgames.com/documentation/unreal-engine/gameplay-framework-quick-reference-in-unreal-engine)
