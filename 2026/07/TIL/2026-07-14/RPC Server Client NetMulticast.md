# RPC: Server / Client / NetMulticast

## 공부하게 된 이유

RPC를 "Server RPC는 클라이언트 → 서버, Client RPC는 서버 → 클라이언트, Multicast는 서버 → 모두"로만 외우고 있었다. 이렇게 외우면 Ownership 조건을 놓친다. Epic 문서를 보면 RPC가 실행되는 위치는 **RPC 종류 × 호출한 머신 × 호출 Actor의 Owning Connection** 세 가지로 정해진다. [Authority와 Ownership](Client-Server%20Architecture와%20서버%20권한.md)을 구분한 뒤에야 이 표가 이해됐다.

## 기본 전제

RPC는 복제되는 Actor나 ActorComponent에 있어야 한다. 일반 함수처럼 호출하지만, 네트워크 규칙에 따라 다른 머신에서 `_Implementation()`이 실행된다.

```cpp
UFUNCTION(Server, Reliable)
void ServerFire();

void AMyCharacter::ServerFire_Implementation()
{
}
```

## Server RPC

| 호출한 머신 | Actor의 Owning Connection | 결과 |
|---|---|---|
| 서버 | 무엇이든 | 서버에서 실행 |
| 클라이언트 | 호출한 클라이언트 | 서버에서 실행 |
| 클라이언트 | 다른 클라이언트 / 서버 / 없음 | **버려짐** |

클라이언트가 자기가 소유하지 않은 월드 Actor(문, 상자 등)에서 Server RPC를 불러도 서버로 가지 않는다. 그래서 보통 이렇게 만든다.

```text
클라이언트 입력
→ 자기 PlayerController나 Pawn의 Server RPC
→ 서버에서 실제 월드 Actor 처리
```

클라이언트가 Server RPC를 보낼 수 있는 이유는 Authority가 있어서가 아니라 Owning Connection을 갖고 있어서다.

## Client RPC

| 호출한 머신 | Actor의 Owning Connection | 결과 |
|---|---|---|
| 서버 | 소유 클라이언트 | 그 클라이언트에서 실행 |
| 서버 | 서버 / 없음 | 서버에서 실행 |
| 클라이언트 | 무엇이든 | 호출한 클라이언트에서 로컬 실행 |

특정 클라이언트에 보내려면 Owning Connection이 있는 Actor가 필요하다. 개인 UI용 Client RPC를 PlayerController에 두는 이유다.

## NetMulticast

| 호출한 머신 | 결과 |
|---|---|
| 서버 | 서버 + **그 Actor가 Relevant한 클라이언트** |
| 클라이언트 | 호출한 클라이언트에서만 로컬 실행 |

Multicast는 "접속한 모든 클라이언트"가 아니다. 호출 순간 Relevant하지 않은 클라이언트는 받지 못한다. 이 차이는 이후 Don't Melt에서 멀리 떨어진 상대에게 투명화가 적용되지 않는 문제로 실제로 겪었다.

## Reliable과 Unreliable

RPC는 기본이 Unreliable이다. Reliable은 Ack가 올 때까지 재전송하고, 앞선 Reliable RPC가 처리되지 않으면 뒤의 RPC도 밀린다. "중요하니까 전부 Reliable"은 좋은 기준이 아니고, 자주 호출되는 RPC에 쓰면 네트워크 큐를 압박한다.

- 현재 연결에서 신뢰 전송이 필요한 저빈도 명령 → Reliable
- 다음 갱신이 이전 것을 대체하는 연출 → Unreliable
- 계속 유지되는 상태 → RPC가 아니라 Property Replication

## WithValidation

```cpp
UFUNCTION(Server, Reliable, WithValidation)
void ServerUseItem(int32 ItemIndex);

bool AMyCharacter::ServerUseItem_Validate(int32 ItemIndex)
{
    return IsValidItemIndex(ItemIndex);
}
```

검증에 실패하면 호출한 클라이언트의 연결이 끊긴다. 하지만 `_Validate`만으로 보안이 완성되지 않는다. `_Implementation()`에서도 거리, 쿨다운, 상태, 소유 여부, 대상 유효성을 서버 규칙으로 다시 검사해야 한다.

## RPC와 Replication 선택

| | RPC | Replicated Property |
|---|---|---|
| 의미 | "지금 이 사건이 일어났다" | "현재 상태는 이것이다" |
| 예 | 발사 연출, 개인 메시지 | HP, MatchPhase, 점수, Ready |
| 늦게 들어온 클라이언트 | 과거 RPC를 받지 못한다 | 현재 값을 받는다 |

경기 결과를 Multicast 한 번으로만 보내면 재접속하거나 늦게 들어온 클라이언트는 결과를 모른다. 복구가 필요한 정보는 Replication에 둔다.

## 쓸 때 확인하는 순서

1. 상태인가 사건인가 → 상태면 Replication부터 검토
2. 어디서 발생하고 누가 받아야 하는가
3. 대상 Actor의 Owner와 Owning Connection은 무엇인가
4. Relevancy가 Multicast 범위를 제한하지 않는가
5. Reliable이 정말 필요한가

## 정리

- RPC 실행 위치는 `RPC 종류 × 호출한 머신 × Owning Connection`으로 판단한다.
- 클라이언트의 Server RPC는 대상 Actor를 그 클라이언트가 소유할 때만 서버에서 실행된다.
- Multicast는 그 순간 Relevant한 클라이언트에만 간다.
- 유지돼야 하는 상태는 RPC가 아니라 Replication으로 보낸다.

## 관련 문서

- [Client-Server Architecture와 서버 권한](Client-Server%20Architecture와%20서버%20권한.md)
- [Replication 기본 구조](Replication%20기본%20구조.md)

## 참고 자료

- [Epic Games - Remote Procedure Calls](https://dev.epicgames.com/documentation/en-us/unreal-engine/remote-procedure-calls-in-unreal-engine)
