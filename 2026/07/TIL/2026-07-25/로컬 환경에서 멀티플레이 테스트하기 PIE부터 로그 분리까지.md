# 로컬 환경에서 멀티플레이 테스트하기: PIE부터 로그 분리까지

## 연결되는 개념

`Client-Server Architecture`, `RPC`, `Replication`, `Network Failure Handling`을 구현해도 서버와 클라이언트를 실제로 분리해서 관찰하지 않으면 네트워크 로직을 제대로 검증하기 어렵다.

여기서는 다음 질문을 기준으로 로컬 멀티플레이 테스트 환경을 정리했다.

```text
어떤 Net Mode로 실행했는가?
        ↓
몇 명의 Player를 만들었는가?
        ↓
같은 Process인가, 별도 Process인가?
        ↓
각 로그가 어느 World / Net Role에서 발생했는가?
```

## 테스트 설정 메모

기존 문서에서 확인 가능한 프로젝트 설정은 다음과 같다.

| 설정 | 기록된 값 |
|---|---|
| Number of Players | `2` |
| Net Mode | `Play As Listen Server` |
| Run Under One Process | **기록 없음 — 실제 설정 확인 필요** |
| Launch Separate Server | **기록 없음 — 실제 설정 확인 필요** |
| Network Emulation | **기록 없음 — 실제 설정 확인 필요** |

테스트 결과를 남길 때는 **실제 사용한 값까지 같이 기록해야 재현 가능한 테스트가 된다.**

특히 `Run Under One Process` 값이 중요하다.

Epic 공식 문서에서 PIE는 여러 World를 생성할 수 있고, `Run Under One Process`를 켜면 여러 Multiplayer Window를 **하나의 Unreal Engine Process** 안에서 실행한다. 끄면 더 실제 Runtime 환경에 가까운 Multi-process 테스트를 할 수 있다.

> 참고  
> Epic Games - Play In Editor Multiplayer Options  
> https://dev.epicgames.com/documentation/unreal-engine/play-in-editor-multiplayer-options-in-unreal-engine

## PIE가 항상 단일 Process인 것은 아니다

기존에는:

```text
PIE
= Editor Process 하나에서 Server + Client를 모두 실행
```

처럼 이해했지만 정확하지 않다.

PIE Multiplayer Test는 설정에 따라 실행 구조가 달라진다.

### Run Under One Process = true

```text
UE Editor Process
├─ Server World
└─ Client World(s)
```

- 빠른 실행
- Blueprint/Debug 반복 확인에 유리
- 하나의 Process 안에 여러 PIE Instance가 존재
- 실제 배포처럼 Process가 완전히 분리된 환경은 아님

### Run Under One Process = false

```text
Editor / Game Process
├─ Server Process
└─ Client Process(es)
```

- 실행 비용은 더 큼
- Process 단위 Lifecycle/Shutdown 문제를 확인하기 유리
- 연결 종료, Global/static 상태, Process별 로그를 구분하기 더 좋음

따라서 테스트 기록에는 단순히 "`PIE 2인 테스트`"가 아니라:

```text
Number of Players = ?
Net Mode = ?
Run Under One Process = ?
```

를 함께 남긴다.

## Net Mode별 의미

Epic 공식 PIE 옵션은 다음 Net Mode를 제공한다.

### Play Standalone

```text
Standalone Game
```

기본적으로 Network Session을 만들지 않는다.

### Play As Listen Server

```text
Host
= Server + Local Player

추가 Window
= Remote Client
```

Listen Server 구조를 빠르게 확인할 때 적합하다.

### Play As Client

```text
Client Window
        +
Background Dedicated Server
```

Local Player가 없는 Dedicated Server 환경에서만 나타나는 버그를 확인할 때 유용하다.

예를 들어 서버 코드가 실수로:

```cpp
GetFirstLocalPlayerFromController()
```

같은 Local Player 존재를 전제로 작성되어 있다면 Listen Server에서는 통과하지만 Dedicated Server에서는 문제가 드러날 수 있다.

## 독립 Process 테스트가 필요한 경우

PIE One-process만으로 다음을 모두 검증했다고 판단하면 안 된다.

```text
Host Process 강제 종료
Client Process 종료
실제 ConnectionLost
Static/Global 상태의 Process 격리
Process별 초기화/Shutdown
```

이런 경우 별도 Process 실행이 더 적절하다.

예:

```text
Host:
MyGame.exe /Game/Maps/MyLevel?listen

Client:
MyGame.exe 127.0.0.1
```

이 방식에서는 Host Process를 실제로 종료해서 Client의 Network Failure 경로를 확인할 수 있다.

## Authority 로그만으로 Server/Client를 구분하지 않는다

기존 로그:

```cpp
HasAuthority()
    ? TEXT("SERVER")
    : TEXT("CLIENT")
```

는 간단하지만 정확한 Network Context 전체를 표현하지 못한다.

`HasAuthority()`는 **현재 Actor의 Local Role이 Authority인가**를 묻는 것이며, "`현재 Process가 Server인가`"와 완전히 같은 질문은 아니다.

예를 들어 Client에서 Local-only로 Spawn한 Non-replicated Actor도 Local Role이 `ROLE_Authority`일 수 있다.

따라서 Network Debug Log에는 최소한 다음 두 정보를 분리해서 남기는 편이 좋다.

```text
NetMode
LocalRole
```

예:

```cpp
const ENetMode NetMode = GetNetMode();

UE_LOG(
    LogTemp,
    Warning,
    TEXT("[NetMode=%d][LocalRole=%s] %s"),
    static_cast<int32>(NetMode),
    *UEnum::GetValueAsString(GetLocalRole()),
    TEXT("CurrentHP Changed")
);
```

더 필요한 경우:

```text
Actor Name
Controller Name
Owner
Owning Connection
PIE Instance
```

까지 추가한다.

## 로그에서 확인할 질문

RPC 하나를 테스트할 때도 단순히 "`로그가 찍혔다`"로 끝내지 않는다.

예를 들어 Server RPC라면:

```text
1. 어느 Client가 호출했는가?
2. RPC 대상 Actor의 Owner는 누구인가?
3. 호출 Client가 Owning Client인가?
4. Server에서 _Implementation 로그가 정확히 한 번 발생했는가?
5. 다른 Client에서는 실행되지 않았는가?
```

NetMulticast라면:

```text
1. Server에서 호출했는가?
2. Server에서 실행됐는가?
3. Actor가 Relevant한 Client에서 실행됐는가?
4. Relevant하지 않은 Client에서는 어떻게 보이는가?
```

처럼 **예상 실행 위치를 먼저 적고 로그를 비교**한다.

## Network Emulation

PIE Multiplayer Options에는 Network Emulation도 존재한다.

설정할 수 있는 대표 요소:

```text
Latency
Packet Loss
Incoming / Outgoing Traffic
Server Only / Client Only / Everyone
```

따라서 기능이 정상 환경에서만 동작한다고 끝내지 않고:

```text
Normal
Average
Bad / Custom
```

조건에서 State Replication과 RPC가 어떻게 보이는지 추가로 검증할 수 있다.

단, Network Emulation 결과는 기록하지 않았다. 따라서 아래 내용은 테스트 방법을 정리한 것이지 실측 결과는 아니다.

## 테스트 결과 기록 형식

실제 테스트 후 다음 표를 채운다.

| 항목 | 값 |
|---|---|
| UE Version | `실제 프로젝트 버전 기입` |
| Number of Players | `2` |
| Net Mode | `Play As Listen Server` |
| Run Under One Process | `실제 값 기입` |
| Network Emulation | `실제 값 기입` |
| Host | `PIE / Separate Process` |
| Client | `PIE / Separate Process` |
| 검증 대상 | `RPC / Replication / Disconnect 등` |

### 실제 로그

```text
[실측 로그 삽입 위치]

Host:
...

Client:
...
```

Host/Client 실행 로그 원문은 아직 기록하지 않았다.

## 정리

- PIE Multiplayer는 항상 단일 Process로 고정되지 않으며 `Run Under One Process` 설정에 따라 실행 구조가 달라진다.
- 테스트 기록에는 `Number of Players / Net Mode / Run Under One Process`를 함께 남겨야 한다.
- 원본에서 확인되는 값은 `2 Players + Play As Listen Server`이며 `Run Under One Process` 값은 추가 확인이 필요하다.
- `HasAuthority()`는 Actor Authority를 확인하는 것이므로 Server/Client Process 구분용 로그와 동일시하지 않는다.

## 관련 개념

- Authority / Ownership
- RPC
- [Replication](../2026-07-14/Replication%20기본%20구조.md)
- [Network Failure](../2026-07-23/Network%20Failure%20Handling.md)
- NetMode
- LocalRole
- Network Emulation

## 추가로 확인할 내용

- 실제 `Run Under One Process` 설정값 기록
- Host / Client 로그 원문 첨부
- 동일 테스트를 One-process / Multi-process에서 각각 수행
