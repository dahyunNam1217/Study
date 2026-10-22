# Network Failure Handling

## 공부하게 된 이유

[ServerTravel](../2026-07-18/ServerTravel과%20GameInstance%20Lifecycle.md)은 정상적인 맵 이동이다. 이번에는 호스트가 종료되거나 연결이 시간 초과됐을 때 실패를 감지하고 처리하는 흐름을 정리했다. 처음에는 "GameInstance의 OnNetworkFailure Delegate"라고 적었는데, 정확히는 `UEngine`이 가진 `FOnNetworkFailure` 이벤트를 GameInstance가 오래 사는 구독자로 듣는 구조다.

## 왜 GameInstance에서 구독하는가

GameInstance는 게임 시작부터 종료까지 맵 이동과 무관하게 유지된다. 네트워크 실패 처리는 특정 레벨 Actor의 수명에 묶이면 안 되는 정책이라 GameInstance가 알맞다. GameInstance가 실패를 일으키는 것이 아니라, 엔진이 Broadcast한 실패를 GameInstance가 관찰한다.

## Init에서 연결, Shutdown에서 해제

```cpp
// Header
FDelegateHandle NetworkFailureHandle;

void UMyGameInstance::Init()
{
    Super::Init();

    if (GEngine)
    {
        NetworkFailureHandle = GEngine->OnNetworkFailure().AddUObject(this, &UMyGameInstance::HandleNetworkFailure);
    }
}

void UMyGameInstance::Shutdown()
{
    if (GEngine && NetworkFailureHandle.IsValid())
    {
        GEngine->OnNetworkFailure().Remove(NetworkFailureHandle);
        NetworkFailureHandle.Reset();
    }

    Super::Shutdown();
}
```

Handle을 보관해 두면 종료할 때 정확히 그 연결 하나만 지울 수 있다. 구독 수명을 GameInstance 수명과 맞춘 것이다.

## 감지와 복구 정책을 나눈다

Handler에서 바로 메인 메뉴를 여는 `OpenLevel`만 호출하면 모든 실패를 똑같이 처리하게 된다. 먼저 `FailureType`과 `ErrorString`을 로그로 남기고, 현재 상태를 확인한 뒤 정책을 고른다.

```cpp
void UMyGameInstance::HandleNetworkFailure(UWorld* World, UNetDriver* NetDriver,
                                           ENetworkFailure::Type FailureType, const FString& ErrorString)
{
    UE_LOG(LogTemp, Error, TEXT("[NetworkFailure] Type=%s Error=%s"),
           *UEnum::GetValueAsString(FailureType), *ErrorString);

    switch (FailureType)
    {
    case ENetworkFailure::ConnectionLost:
        HandleConnectionLost(ErrorString);
        break;
    case ENetworkFailure::ConnectionTimeout:
        HandleConnectionTimeout(ErrorString);
        break;
    default:
        HandleGenericNetworkFailure(FailureType, ErrorString);
        break;
    }
}
```

```text
엔진 실패 이벤트 → FailureType·ErrorString 기록 → 현재 상태 확인 → 복구 정책 → 안내 UI / 메뉴 복귀
```

자동 재접속은 그다음 단계다. 먼저 "실패 감지 → 중복 처리 방지 → 안내 표시 → 안전한 메뉴로 복귀"를 안정적으로 만든다.

## PIE에서 주의할 점

`OnNetworkFailure`는 `UEngine`의 이벤트인데, PIE에서는 인스턴스마다 GameInstance가 따로 만들어진다. `Run Under One Process`에서는 여러 PIE 인스턴스가 한 엔진 프로세스를 공유하므로, 전달된 `World`와 `NetDriver`가 정말 내 GameInstance의 것인지 확인해야 한다.

## 이후 프로젝트에서 확인한 것

이 구조를 Don't Melt의 `UDMGameInstance`에 적용하면서 세 가지를 실제로 겪었다.

| 상황 | 원인 | 처리 |
|---|---|---|
| 로비 → 경기 이동 중 일부 클라이언트가 "호스트 연결 끊김"으로 튕김 | Non-Seamless Travel의 정상적인 재접속이 실패 이벤트로 올라옴 | `TravelURL` 또는 `PendingNetGame`이 있으면 이동 중으로 보고 무시 |
| 접속 준비 단계 실패에서 안내가 사라짐 | Pending 단계의 실패 이벤트에는 `World`가 없음 | 자기 Pending NetDriver인지로 판별 |
| PIE에서 다른 인스턴스의 실패를 내 실패로 처리 | 위에서 걱정한 대로 인스턴스들이 이벤트를 공유 | NetDriver 소유 여부로 거름 |

의도적으로 방을 나가는 경우도 실패로 보지 않도록 나간 World를 따로 기록했다.

## 정리

- `OnNetworkFailure`는 GameInstance가 아니라 `UEngine`의 이벤트이고, GameInstance는 오래 사는 구독자다.
- Init에서 연결하고 Shutdown에서 Handle로 해제해 구독 수명을 맞춘다.
- 감지와 복구 정책을 나누면 실패 종류별로 다르게 처리할 수 있다.
- 실제로는 "정상적인 끊김"과 "다른 인스턴스의 실패"를 걸러 내는 것이 더 큰 문제였다.

## 관련 문서

- [AddUObject와 FDelegateHandle](../../../08/TIL/2026-08-04/AddUObject와%20FDelegateHandle.md)
- [재접속 기반 Delegate Regression Test](../2026-07-25/재접속%20기반%20Delegate%20Regression%20Test.md)

## 참고 자료

- [Epic Games - UEngine](https://dev.epicgames.com/documentation/unreal-engine/API/Runtime/Engine/UEngine)
- [Epic Games - UGameInstance](https://dev.epicgames.com/documentation/unreal-engine/API/Runtime/Engine/UGameInstance)
