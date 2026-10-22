# Replication 기본 구조

## 공부하게 된 이유

[Client-Server Architecture](Client-Server%20Architecture와%20서버%20권한.md)에서 복제되는 Actor의 실제 상태는 서버가 관리한다는 원칙을 정리했다. Replication은 그 서버 상태를 원격 클라이언트의 Actor 사본에 전달하는 방식이다. `Replicated` → `DOREPLIFETIME`만 외우지 않고, 엔진이 **클래스 단위로 복제 규칙을 만들고 인스턴스별 변경을 연결마다 전달하는 구조**까지 정리했다.

## 기본 흐름

```text
[서버] 복제 Property 변경
   → Replication System
   → 그 Actor가 Relevant한 클라이언트
[클라이언트] Actor 사본의 Property 갱신 → RepNotify → UI·연출
```

복제는 서버 → 클라이언트 방향이다. 클라이언트가 로컬 사본을 바꿔도 서버 값은 바뀌지 않고, 다음 갱신 때 다시 덮어써진다.

## 필요한 세 가지

1. **Actor 자체가 복제 대상이어야 한다.** Property에 `Replicated`를 붙여도 `bReplicates = true`가 아니면 복제되지 않는다. Component에 상태를 두면 Component 복제 설정도 따로 켠다.
2. **Property 표시**

```cpp
UPROPERTY(Replicated)
float CurrentHP = 100.0f;
```

3. **복제 규칙 등록** (`#include "Net/UnrealNetwork.h"`)

```cpp
void AMyActor::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(AMyActor, CurrentHP);
    DOREPLIFETIME_CONDITION(AMyActor, PrivateValue, COND_OwnerOnly);
}
```

## DOREPLIFETIME는 인스턴스 변수를 등록하는 것이 아니다

처음에는 `DOREPLIFETIME`이 "이 인스턴스의 변수를 실행 중에 배열에 등록한다"고 이해했다. Epic의 `FRepLayout` 문서를 보면 복제 레이아웃은 **타입마다 하나**이고, 그 타입의 모든 복제 Property 정보를 갖는다. 즉 `GetLifetimeReplicatedProps`는 "이 클래스는 어떤 Property를 어떤 조건으로 복제하는가"를 선언하는 규칙이다. 실제 값과 변경 이력은 이 레이아웃을 기준으로 객체·연결마다 따로 관리된다.

레이아웃에는 Property 타입, 직렬화, 변경 비교, RepNotify, 복제 조건(`COND_OwnerOnly` 등)이 함께 들어간다.

## RepNotify

```cpp
UPROPERTY(ReplicatedUsing = OnRep_CurrentHP)
float CurrentHP;

UFUNCTION()
void OnRep_CurrentHP(float OldHP);
```

RepNotify는 값이 클라이언트에 복제됐을 때 클라이언트에서 호출된다. 인자로 이전 값을 받으면 변화량을 비교할 수 있다.

### 서버에서는 OnRep이 자동으로 불리지 않는다

C++에서 서버가 `CurrentHP = NewHP;`로 값을 바꿔도 서버의 `OnRep_CurrentHP`는 실행되지 않는다. Listen Server 호스트에서도 같은 후속 처리가 필요하면 공통 함수로 묶는다.

```cpp
void AMyActor::SetCurrentHP(float NewHP)
{
    if (!HasAuthority())
    {
        return;
    }

    const float OldHP = CurrentHP;
    CurrentHP = NewHP;
    HandleHealthChanged(OldHP, CurrentHP); // 서버
}

void AMyActor::OnRep_CurrentHP(float OldHP)
{
    HandleHealthChanged(OldHP, CurrentHP); // 원격 클라이언트
}
```

## UI까지 이어지는 흐름

```text
[서버]       피해 검증 → HealthComponent.CurrentHP 변경
[클라이언트] CurrentHP 갱신 → OnRep → OnHealthChanged Delegate → HUD
```

UI는 RPC나 패킷을 알 필요 없이 상태 변경 이벤트만 받는다. 네트워크 계층은 상태를 갱신하고, 표현 계층은 그 변화를 보여 주는 식으로 책임이 나뉜다.

## RPC와 함께 쓸 때

```text
클라이언트 발사 입력 → Server RPC → 서버 피격·피해 검증 → CurrentHP 변경 → Replication
```

RPC는 요청(사건), Replication은 결과(상태)를 담당한다. 이 조합이 클라이언트-서버 게임플레이의 기본 흐름이다.

## 정리

- 복제 Property는 서버의 상태를 클라이언트로 전달한다. Actor 복제도 켜져 있어야 한다.
- `GetLifetimeReplicatedProps`는 인스턴스 등록이 아니라 클래스의 복제 규칙 선언이다.
- 서버는 OnRep이 자동 호출되지 않으므로, 공통 처리 함수를 두어 호스트와 클라이언트의 후속 처리를 맞춘다.

## 관련 문서

- [RPC: Server / Client / NetMulticast](RPC%20Server%20Client%20NetMulticast.md)
- [Gameplay State와 UI Synchronization](../../../08/TIL/2026-08-21/Gameplay%20State와%20UI%20Synchronization.md)

## 참고 자료

- [Epic Games - Replicate Actor Properties](https://dev.epicgames.com/documentation/en-us/unreal-engine/replicate-actor-properties-in-unreal-engine)
- [Epic Games - FRepLayout](https://dev.epicgames.com/documentation/unreal-engine/API/Runtime/Engine/FRepLayout)
