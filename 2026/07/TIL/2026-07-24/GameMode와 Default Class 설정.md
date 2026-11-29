# GameMode와 Default Class 설정

## 궁금했던 점

원하는 Character가 Spawn되지 않을 때, C++ Constructor의 `DefaultPawnClass`만 계속 의심하다가 놓치기 쉬운 지점이 있었다. GameMode 문제는 항상 두 단계로 나눠야 한다.

```text
1. 지금 어떤 GameMode가 실제로 선택됐는가?
2. 그 GameMode의 Default Class는 무엇인가?
```

## 개념과 동작 방식

### 1단계: GameMode 선택

유효한 URL의 `?game=` 클래스가 World Settings보다 우선한다. 둘 다 클래스를 정하지 못했다면 맵 접두사를 시도한 뒤 전역 기본값을 사용한다. URL alias는 URL의 이름을 클래스로 해석하는 데 쓰인다.

```text
유효한 URL ?game= Option
        ↓
Per-map World Settings Override
        ↓
Map Prefix
        ↓
Global Default GameMode (Project Settings → Maps & Modes)
```

일반 Editor 프로젝트에서는 Project Settings와 해당 Map의 World Settings Override 두 곳만 확인해도 대부분 문제를 좁힐 수 있다. Network Travel이나 Command-line URL Option(`?game=`)을 쓴다면 이 값이 추가로 개입할 수 있다는 것도 알고 있어야 한다.

### 2단계: 선택된 GameMode의 Default Class

GameMode가 결정된 뒤, 그 Class가 어떤 Gameplay Framework Class를 Spawn할지 확인한다.

```cpp
AMyGameMode::AMyGameMode()
{
    DefaultPawnClass = AMyCharacter::StaticClass();
    PlayerControllerClass = AMyPlayerController::StaticClass();
    PlayerStateClass = AMyPlayerState::StaticClass();
    GameStateClass = AMyGameState::StaticClass();
}
```

대표 Property: `DefaultPawnClass`, `PlayerControllerClass`, `PlayerStateClass`, `GameStateClass`, `HUDClass`, `SpectatorClass`. 이 값들은 GameMode Blueprint에서도 설정할 수 있다.

### StaticClass와 TSubclassOf

`AMyCharacter::StaticClass()`가 저장하는 것은 `AMyCharacter` Instance가 아니라 해당 Type의 `UClass` 정보, 즉 Class Reference다.

```cpp
UPROPERTY(EditDefaultsOnly)
TSubclassOf<APawn> PawnClass; // APawn 또는 그 Derived Class만 선택 가능한 Class Reference
```

## 코드 예시

C++ Constructor Default와 Blueprint Child Default는 다음 순서로 적용된다.

```text
Native Constructor Default
        ↓
Blueprint Class Default Override
        ↓
실제 GameMode Instance
```

```cpp
// C++
AMyGameMode::AMyGameMode()
{
    DefaultPawnClass = AMyCharacter::StaticClass();
}
```

`BP_MyGameMode`(위 클래스를 상속한 Blueprint)에서 `Default Pawn Class`를 `BP_MyCharacter`로 바꾸면, 그 값이 C++ 기본값을 덮어쓴다.

## 언제 사용하는가

### GameMode Selection 문제인 경우
"원하는 클래스가 아예 아무것도 안 뜬다"거나 "전혀 다른 Rule로 동작한다"면, `DefaultPawnClass`를 고치기 전에 지금 이 Map에서 실제로 선택된 GameMode 자체가 맞는지부터 확인한다.

### Default Class Resolution 문제인 경우
GameMode 자체는 맞는데 특정 Pawn/Controller/State 타입만 다르게 나온다면, 그 GameMode의 Default Class Property와 Blueprint Override 여부를 확인한다.

### 확인 순서
```text
1. 현재 Map의 실제 GameMode는?
2. World Settings Override가 있는가?
3. URL/Travel Option이 GameMode를 바꾸는가?
4. 선택된 GameMode의 DefaultPawnClass는?
5. BP GameMode가 C++ Default를 Override했는가?
6. Spawn Rule / PlayerStart에 별도 문제가 있는가?
```

이 순서를 따르면 C++ Constructor만 계속 고치는 시행착오를 피할 수 있다.

## 헷갈리기 쉬운 부분

- C++ Constructor의 값을 바꿨는데 결과가 그대로일 때, Blueprint Child가 이미 다른 Default를 Override하고 있다는 가능성을 확인하지 않는 것.
- Project Settings의 Default GameMode만 보고 Map별 World Settings Override를 확인하지 않는 것 — Override가 있으면 그쪽이 우선한다.
- GameMode를 Client가 읽어야 하는 State(MatchPhase, Score, Result 등)의 저장소로 쓰는 것 — GameMode는 Server에만 존재하므로, 이런 State는 `GameStateClass`로 어떤 GameState 타입을 쓸지만 GameMode가 선택하고, 실제 값은 GameState가 소유해야 한다.

## 프로젝트 메모

Lobby/Match Map 각각의 실제 GameMode Override, C++ Default와 BP Override 비교, `?game=` Travel Option 사용 시 실제 선택 Class 로그는 아직 기록하지 않았다.

## 정리

GameMode 문제는 "선택된 GameMode가 무엇인가"와 "그 GameMode의 Default Class가 무엇인가"를 항상 분리해서 확인해야 하며, Project Settings보다 World Settings Override가, 그보다 URL/Travel Option이 더 높은 우선순위를 가진다는 것을 기준으로 삼는다.

## 관련 문서

- [Unreal Gameplay Framework](Unreal%20Gameplay%20Framework.md)
- [Unreal 객체 계층과 UObject](Unreal%20객체%20계층과%20UObject.md)

## 참고 자료

- https://dev.epicgames.com/documentation/unreal-engine/game-mode-and-game-state-in-unreal-engine
- https://dev.epicgames.com/documentation/unreal-engine/project-section-of-the-unreal-engine-project-settings
