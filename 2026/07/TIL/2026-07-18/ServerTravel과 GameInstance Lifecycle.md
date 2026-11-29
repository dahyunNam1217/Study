# ServerTravel과 GameInstance Lifecycle

## 연결되는 개념

`Multiplayer Match Flow`에서 Match가 끝난 뒤 Lobby 또는 다음 Map으로 이동하는 흐름을 다뤘다.

기존에는:

```text
ServerTravel
→ GameMode / GameState / PlayerController / PlayerState / Pawn 모두 파괴
→ GameInstance만 유지
```

처럼 일반화했지만, 이 설명은 **Non-Seamless Travel과 Seamless Travel을 구분하지 않아 부정확하다.**

Travel 방식부터 구분해 본다.

```text
Non-Seamless Travel
vs
Seamless Travel
```

그리고 "`어디에 데이터를 저장할 것인가`"를 단순히 GameInstance 하나로 결정하지 않고:

```text
Persistence 범위
+
Network Replication 필요성
```

으로 판단한다.

## ServerTravel의 역할

`UWorld::ServerTravel()`은 Server가 새로운 World/Level로 이동하고 연결된 Client들도 따라 이동하게 하는 Multiplayer Travel API다.

```cpp
GetWorld()->ServerTravel(
    TEXT("/Game/Maps/NextMap")
);
```

Epic 공식 Multiplayer Travel 문서:

```text
Server only
Server를 새 World로 이동
Connected Clients가 따라감
```

> 참고  
> Epic Games - Travelling in Multiplayer  
> https://dev.epicgames.com/documentation/unreal-engine/travelling-in-multiplayer-in-unreal-engine

중요:

```text
ServerTravel
= 항상 Non-Seamless
```

도 아니고:

```text
ServerTravel
= 항상 Seamless
```

도 아니다.

GameMode의 Seamless Travel 설정에 따라 흐름이 달라질 수 있다.

## Non-Seamless Travel

Epic 문서에서는 Non-Seamless Travel을 Blocking Travel로 설명하며 Client가 Server에서 Disconnect된 후 새 Map이 준비된 Server에 Reconnect하는 흐름이 포함될 수 있다고 설명한다.

```text
Current Connection
        ↓
Disconnect
        ↓
Map Travel
        ↓
Reconnect
```

또 `UEngine::Browse`는 항상 Non-Seamless이고 현재 Client를 Disconnect시키는 Hard Reset 성격을 가진다.

이 방식에서는 Level Actor Instance의 지속성을 기대하면 안 된다.

## Seamless Travel

Seamless Travel은 Connection을 유지하면서 Transition Map을 거쳐 새 World로 이동한다.

설정:

```cpp
bUseSeamlessTravel = true;
```

그리고 필요에 따라 Transition Map을 설정한다.

Epic `UWorld::SeamlessTravel` 문서는 이 경로가 Network Communication을 끊지 않고 진행된다고 설명한다.

> 참고  
> Epic Games - UWorld::SeamlessTravel  
> https://dev.epicgames.com/documentation/unreal-engine/API/Runtime/Engine/UWorld/SeamlessTravel

## Seamless Travel에서는 일부 Actor가 유지될 수 있다

가장 중요한 수정점이다.

Epic 공식 문서에서 기본적으로 Seamless Travel 간 유지 가능한 Actor에는 다음이 포함된다.

```text
Server:
- 전환 맵으로 넘어가는 단계의 GameMode Actor
- valid PlayerState를 가진 Controllers
- 모든 PlayerControllers
- GameMode가 GetSeamlessTravelActorList에 추가한 Actor

Server / Client:
- Local PlayerControllers
- Local PlayerController가
  GetSeamlessTravelActorList에 추가한 Actor
```

즉:

```text
Travel
→ GameInstance만 생존
```

은 Seamless Travel에서 틀린 설명이다.

> 참고  
> https://dev.epicgames.com/documentation/unreal-engine/travelling-in-multiplayer-in-unreal-engine

## 그렇다고 모든 Actor가 자동 유지되는 것도 아니다

Seamless Travel은 **지정된 Actor를 선택적으로 Carry Over**할 수 있는 구조다.

따라서:

```text
GameState
모든 Pawn
모든 Level Actor
모든 UI
```

가 그대로 유지된다고 가정해서도 안 된다.

어떤 Actor가 새 World에서도 동일 Instance로 필요한지, 새 Instance로 생성돼도 되는지 구분한다.

Player State와 관련한 데이터도 "`무조건 동일 Object가 살아남는다`"라고 외우기보다 Seamless Travel의 복사/유지 Hook과 프로젝트 동작을 실제로 검증한다.

## GameInstance의 실제 역할

`UGameInstance`는 Game Instance 생성부터 Shutdown까지 유지되는 장수명 Object다.

그리고 중요한 Network 특성:

```text
Server
→ Server 자신의 GameInstance

Client A
→ Client A 자신의 GameInstance

Client B
→ Client B 자신의 GameInstance
```

즉 **GameInstance 자체는 Replicated Shared State가 아니다.**

따라서:

```text
모든 Player가 알아야 하는 Match Score
→ GameInstance
```

처럼 넣어도 자동으로 Server/Client가 동기화되지 않는다.

GameInstance에 적합한 데이터:

```text
Local Profile
Session/Connection 관련 Context
Map을 넘어 유지할 Local Setting
Subsystem/Online Service Reference
Travel 간 유지해야 하지만 Network Replication이 필요 없는 Process-local State
```

## 데이터 저장 위치 판단: Persistence × Replication

### 현재 Match/Map에서만 필요 + Server Rule

```text
GameMode
```

### 현재 Match에서 모든 Client가 알아야 함

```text
GameState
```

### Player별이고 모든 Client에 공유할 필요가 있음

```text
PlayerState
```

### Owning Client만을 위한 Controller/UI Context

```text
PlayerController
```

### Map을 넘어 Process Lifetime 동안 유지 + 자동 Replication 불필요

```text
GameInstance / GameInstanceSubsystem
```

### Seamless Travel에서 Actor Instance 자체를 유지해야 함

```text
GetSeamlessTravelActorList
또는 기본 Persistence 대상인지 검토
```

즉 질문 순서:

```text
얼마나 오래 유지해야 하는가?
        ↓
누가 이 데이터를 알아야 하는가?
        ↓
Replication이 필요한가?
        ↓
Object 자체를 유지해야 하는가,
State만 새 Object에 복원하면 되는가?
```

이다.

## Match Flow에 적용

예:

```text
Lobby
→ Match Map
→ Result Map
```

### Session/Local Connection 정보

```text
GameInstance
```

### MatchPhase / Team Score

```text
Match GameState
```

### Ready / Player Score

```text
PlayerState
```

### Match 종료 후 다음 Map까지 가져갈 결과

두 가지 방식이 가능하다.

```text
A. Seamless Travel Persistence/Copy 경로 활용
B. Server-side Persistent System에 저장 후
   새 GameState/PlayerState에 복원
```

"`레벨을 넘으니 무조건 GameInstance`"로 결정하지 않는다.

## 테스트 로그

Travel 전후 객체의 생성 식별자와 생성·종료 이벤트를 함께 기록해 동일 인스턴스인지 확인한다. 주소는 재사용될 수 있다.

```cpp
UE_LOG(
    LogTemp,
    Warning,
    TEXT(
        "[Travel] %s %p"
    ),
    *GetNameSafe(this),
    this
);
```

확인 대상:

```text
GameInstance
GameMode
GameState
PlayerController
PlayerState
Pawn
```

테스트 Matrix:

| Travel | bUseSeamlessTravel | 확인 |
|---|---:|---|
| Non-Seamless | false | Object Instance 변화 |
| Seamless | true | Persist 대상 Instance 변화 |

Travel 방식별 실행 로그는 아직 기록하지 않았다.

## 정리

- `ServerTravel`은 Server가 Map을 전환하고 Connected Client를 따라오게 하는 Multiplayer Travel API다.
- Non-Seamless와 Seamless Travel을 먼저 구분해야 Object Lifecycle을 정확히 설명할 수 있다.
- Seamless Travel에서는 전환 맵으로 갈 때와 목적지로 갈 때의 유지 목록이 다르다. 목적지의 GameMode 초기화와 Controller 교체 가능성은 별도로 확인한다.
- "`GameInstance만 살아남는다`"는 일반화는 Seamless Travel에서 틀리다.

## 추가로 확인할 내용

- Non-Seamless / Seamless에서 Object Address를 생성 식별자, World 및 Travel 단계와 함께 비교
- 실제 프로젝트의 `bUseSeamlessTravel` 값 기록
- Match State 중 GameInstance에 잘못 저장한 Network Shared State가 없는지 점검
