# Client-Server Architecture와 서버 권한

## 연결되는 개념

`Unreal Gameplay Framework`에서:

```text
GameMode
→ Server Only

GameState
→ Server + Clients

PlayerController
→ Server + Owning Client
```

라는 존재 범위를 정리했다.

이 배치를 이해하려면 네트워크에서 자주 혼동하는 네 개념을 구분할 필요가 있다.

```text
Authority
Ownership
Owning Connection
Local Role
```

Epic 공식 문서도 **Actor Role/Authority와 Ownership은 같은 개념이 아니라고 명시**한다.

> 참고  
> Epic Games - Actor Role and Remote Role  
> https://dev.epicgames.com/documentation/en-us/unreal-engine/actor-role-and-remote-role-in-unreal-engine  
>
> Epic Games - Actor Owner and Owning Connection  
> https://dev.epicgames.com/documentation/en-us/unreal-engine/actor-owner-and-owning-connection-in-unreal-engine

## Server-Authoritative Model

Unreal Multiplayer는 기본적으로 Server-authoritative Client-Server 구조를 사용한다.

```text
Client
Input / 요청
        ↓
Server
게임 규칙 검증
상태 변경
        ↓
Replication / RPC
        ↓
Clients
결과 반영
```

예:

```text
Client:
"공격 버튼을 눌렀다"

Server:
실제로 공격 가능한가?
Cooldown이 끝났는가?
Hit가 유효한가?
Damage를 얼마나 적용할 것인가?

Client:
Server가 확정한 결과 표시
```

중요한 것은 "`Client는 아무것도 계산하지 않는다`"가 아니다.

Client Prediction, Local UI, Animation 등 Client-side 로직도 존재하지만 **최종 Gameplay Truth를 Server가 확정**한다는 의미다.

## Authority: 이 Actor Copy의 권한

Authority는 Actor의 Network Role과 연결된다.

```cpp
if (HasAuthority())
{
    // 이 Actor Copy의 Local Role == ROLE_Authority
}
```

또는:

```cpp
const ENetRole Role = GetLocalRole();
```

Replicated Actor의 일반적인 구조:

```text
Server Copy
LocalRole = ROLE_Authority

Owning Client Copy
LocalRole = ROLE_AutonomousProxy
(주로 Player-controlled Pawn)

Other Client Copy
LocalRole = ROLE_SimulatedProxy
```

### 중요한 예외

`HasAuthority()`를:

```text
"현재 Machine이 Server인가?"
```

와 완전히 동일하게 보면 안 된다.

Client가 Local-only로 Spawn한 **Non-replicated Actor**는 Client에서도 Local Role이 `ROLE_Authority`일 수 있다.

따라서:

```text
Actor Authority 확인
→ HasAuthority / GetLocalRole

Process/World Net Mode 확인
→ GetNetMode
```

를 구분한다.

## Ownership: Actor가 논리적으로 누구에게 속하는가

모든 `AActor`는 Owner Pointer를 가질 수 있다.

```cpp
AActor* Owner = GetOwner();
```

하지만:

```text
Owner가 있다
=
그 Client가 Authority를 가진다
```

가 아니다.

예:

```text
Server의 Player Pawn
LocalRole = Authority
Owner = 해당 PlayerController

Owning Client의 Pawn Copy
LocalRole = AutonomousProxy
```

Client가 Pawn을 소유해도 Server의 Authoritative State를 마음대로 바꾸는 권한을 얻는 것은 아니다.

Ownership의 핵심 용도는:

```text
RPC Routing
Owner-only Relevancy
Conditional Property Replication
```

등이다.

## Owning Connection

Actor의 Owner Chain을 따라가 최종적으로 PlayerController에 연결되면, 그 PlayerController에 실제 원격 연결이 있는 경우 그에 대응하는 Network Connection이 Actor의 **Owning Connection**이 된다.

개념:

```text
NetConnection
    ↓
PlayerController
    ↓ owns
Pawn
    ↓ owns
Weapon Actor
```

이 경우 Pawn과 Weapon은 같은 Client Connection에 귀속될 수 있다.

Owning Connection은 특히 RPC에서 중요하다.

```text
Client RPC
→ 어느 Client로 보내야 하는가?

Server RPC
→ 이 Client가 이 Actor에 RPC를 보낼 권리가 있는가?
```

를 결정하는 핵심 정보다.

## PlayerController의 존재 범위

Epic 공식 `APlayerController` 문서:

```text
Server
→ 모든 Player의 PlayerController 존재

Client
→ 자신의 PlayerController만 존재

Client
→ 다른 Remote Player의 PlayerController는 존재하지 않음
```

따라서 개인 UI/Client RPC에 PlayerController가 적합한 이유가 여기에 있다.

```text
Server
PC_A
PC_B

Client A
PC_A

Client B
PC_B
```

반대로 모든 Player가 알아야 하는 Player Data는 `PlayerState`에 둔다.

`PlayerState`는 Server에서 Player마다 생성되며 모든 Client에 Replicate된다.

## 네 개념 비교

| 개념 | 질문 | 대표 API/값 |
|---|---|---|
| Authority | 이 Actor Copy의 True State를 누가 제어하는가? | `HasAuthority`, `GetLocalRole` |
| Ownership | 이 Actor의 논리적 Owner는 누구인가? | `GetOwner()` |
| Owning Connection | 어느 Client Connection에 귀속되는가? | `GetNetConnection()` / Owner Chain |
| Local Role | 현재 Machine에서 이 Actor의 Network Role은 무엇인가? | `ROLE_Authority`, `AutonomousProxy`, `SimulatedProxy` |

이 네 질문을 하나의 "`서버 권한`"으로 합치지 않는다.

## Listen Server에서 더 헷갈리는 이유

Listen Server는 Host Player가 Server Process 안에서 Local Player 역할도 함께 수행한다.

```text
Listen Server
├─ Server Authority Logic
├─ GameMode
├─ 모든 PlayerController의 Server Copy
└─ Host Local Player Input/UI
```

따라서 Host 화면에서 잘 동작한다는 사실만으로 Remote Client 구조가 올바르다고 판단하면 안 된다.

대표적인 실수:

```text
Host에서 UI 보임
→ Client RPC 없이도 된다고 착각

Host Character의 Actor가 Authority
→ 모든 Client도 같은 코드 경로일 거라고 착각
```

Remote Client Window에서 별도로 검증해야 한다.

## 코드 작성 시 질문 순서

Network 코드에서 다음 순서로 확인한다.

```text
1. 현재 코드가 어떤 Actor에서 실행되는가?
        ↓
2. 그 Actor의 LocalRole은?
        ↓
3. Actor Owner는 누구인가?
        ↓
4. Owning Connection이 존재하는가?
        ↓
5. 현재 Machine NetMode는?
        ↓
6. 이 작업은 Authority가 결정해야 하는가?
        ↓
7. 결과를 누구에게 전달해야 하는가?
```

이 구조를 익히면 "`HasAuthority만 붙이면 Network 코드가 된다`"는 접근을 피할 수 있다.

## 정리

- Authority와 Ownership은 서로 다른 개념이다.
- Replicated Actor의 Authority는 일반적으로 Server에 있으며 Client의 Ownership이 Authority를 이전시키지 않는다.
- Ownership과 Owning Connection은 RPC Routing, Relevancy, 조건부 Replication에 중요하다.
- `HasAuthority()`는 현재 Actor의 Local Role을 검사하는 것이므로 "`이 Process가 서버인가`"의 완전한 대체가 아니다.

## 관련 개념

- [Gameplay Framework](../2026-07-24/Unreal%20Gameplay%20Framework.md)
- [Actor Lifecycle](../../../08/TIL/2026-08-24/Actor%20Lifecycle.md)
- PlayerController
- PlayerState
- Listen Server

## 추가로 확인할 내용

- Host / Remote Client에서 동일 Pawn의 LocalRole 로그 비교
- PlayerController / Pawn / Weapon의 Owner Chain 출력
- Non-replicated Local Actor에서 HasAuthority 결과 확인
