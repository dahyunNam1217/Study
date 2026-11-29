# Replication 기본 구조

## 연결되는 개념

`Client-Server Architecture`에서 Replicated Actor의 True State는 Server가 관리한다는 원칙을 정리했다.

Replication은 그 Server State를 Remote Client의 Actor Copy에 전달하는 메커니즘이다.

이번에는:

```text
Replicated Property
→ DOREPLIFETIME
```

만 외우지 않고 Engine이 **Class 단위 Replication Layout을 구성하고 Instance별 상태 변화를 Connection에 전달하는 구조**까지 확장해서 정리한다.

## 기본 데이터 흐름

```text
Server Authoritative Actor
        ↓
Replicated Property 변경
        ↓
Replication System
        ↓
해당 Actor가 Relevant한 Client
        ↓
Client Actor Copy의 Property 갱신
        ↓
RepNotify
        ↓
Client-side 반응/UI
```

Epic 공식 Property Replication 문서에서 Replicated Property Update는 **Server → Client 방향**으로 전달된다.

Client가 Local Copy를 임의로 바꾸더라도 Server Truth를 변경하지 못하며, 이후 Server Update가 오면 다시 교정될 수 있다.

> 참고  
> Epic Games - Replicate Actor Properties  
> https://dev.epicgames.com/documentation/en-us/unreal-engine/replicate-actor-properties-in-unreal-engine

## 복제에 필요한 세 가지

1. Actor를 복제 대상으로 설정한다. Component의 상태를 보내려면 Component 복제도 설정한다.
2. 속성에 `Replicated` 또는 `ReplicatedUsing`을 지정한다.
3. 아래 C++ 발췌처럼 `GetLifetimeReplicatedProps`에서 `Super`를 호출하고 복제 속성과 조건을 등록한다.

## Actor 자체가 Replicate되어야 한다

```cpp
AMyActor::AMyActor()
{
    bReplicates = true;
}
```

Property에 `Replicated`를 붙였더라도 Actor 자체가 Network Replication 대상이 아니면 원하는 Actor Property Replication이 이루어지지 않는다.

Component에 Replicated State를 둘 경우 Component Replication 설정도 별도로 확인한다.

## UPROPERTY(Replicated)

```cpp
UPROPERTY(Replicated)
float CurrentHP = 100.0f;
```

이 선언은 Property가 Replication System에 참여하도록 표시한다.

하지만 Class의 Lifetime Replication Rule도 정의해야 한다.

```cpp
virtual void GetLifetimeReplicatedProps(
    TArray<FLifetimeProperty>&
        OutLifetimeProps
) const override;
```

## DOREPLIFETIME은 "인스턴스마다 변수 하나를 등록"하는 개념이 아니다

```cpp
void AMyActor::
GetLifetimeReplicatedProps(
    TArray<FLifetimeProperty>&
        OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(
        OutLifetimeProps
    );

    DOREPLIFETIME(
        AMyActor,
        CurrentHP
    );
}
```

기존에는:

```text
UPROPERTY
→ 자격 표시

DOREPLIFETIME
→ 이 Instance 변수를 실행 중 Array에 등록
```

처럼 이해했지만 Engine 구조를 지나치게 단순화한 설명이다.

Epic의 `FRepLayout` 문서는:

```text
특정 UClass / UStruct / UFunction Type의
모든 Replicated Property Layout을 보관

하나의 Type에 FRepLayout은 하나
```

라고 설명한다.

즉 `GetLifetimeReplicatedProps`와 `DOREPLIFETIME`은 **Class가 어떤 Property를 어떤 Lifetime Rule로 Replicate할지 구성하는 선언적 규칙**으로 이해하는 편이 정확하다.

각 Object/Connection에는 이 Layout을 기반으로 Instance State와 변경 이력이 별도로 관리된다.

> 참고  
> Epic Games - FRepLayout  
> https://dev.epicgames.com/documentation/unreal-engine/API/Runtime/Engine/FRepLayout

## Replication Layout에 조건도 포함된다

단순:

```cpp
DOREPLIFETIME(
    AMyActor,
    CurrentHP
);
```

뿐 아니라:

```cpp
DOREPLIFETIME_CONDITION(
    AMyActor,
    PrivateValue,
    COND_OwnerOnly
);
```

처럼 Connection 조건을 지정할 수 있다.

따라서 Replication Layout은 단순 "`이 변수 전송`" 목록이 아니라:

```text
Property Type/Layout
Serialization
Change Comparison
RepNotify
Replication Condition
```

같은 규칙을 포함하는 구조다.

## RepNotify

```cpp
UPROPERTY(
    ReplicatedUsing=OnRep_CurrentHP
)
float CurrentHP;
```

```cpp
UFUNCTION()
void OnRep_CurrentHP(
    float OldHP);
```

클라이언트가 복제 속성을 수신하면 등록한 통지 정책에 따라 `OnRep`가 호출된다. `REPNOTIFY_OnChanged`는 수신 값이 로컬 값과 달라졌을 때 알리고, `REPNOTIFY_Always`는 값이 같아도 실제로 수신할 때마다 알린다. 두 정책은 `DOREPLIFETIME_CONDITION_NOTIFY`로 지정할 수 있다. `Always`는 서버가 매 틱 값을 보낸다는 뜻이 아니다. 전송 자체는 변경 감지, 복제 조건, Actor relevancy 등에 따른다. 이전 값을 인자로 받으면 새 값과 비교할 수 있다.

## Server와 Client의 동일 후속 처리를 분리한다

C++에서 Server가:

```cpp
CurrentHP = NewHP;
```

라고 직접 값을 바꿨다고 Remote Client처럼 `OnRep_CurrentHP`가 Network Receive 과정으로 실행되는 것은 아니다.

따라서 Server/Listen Host에서도 같은 State Change Event가 필요하다면 공통 함수를 둔다.

```cpp
void AMyActor::SetCurrentHP(
    float NewHP)
{
    if (!HasAuthority())
    {
        return;
    }

    const float OldHP = CurrentHP;

    CurrentHP = NewHP;

    HandleHealthChanged(
        OldHP,
        CurrentHP
    );
}
```

Client:

```cpp
void AMyActor::OnRep_CurrentHP(
    float OldHP)
{
    HandleHealthChanged(
        OldHP,
        CurrentHP
    );
}
```

이 구조를 사용하면:

```text
Server Local State Change
→ Shared Handler

Remote Client Replication
→ OnRep
→ Shared Handler
```

로 후속 로직을 통일할 수 있다.

## UI까지 이어지는 실제 흐름

Health Component를 예로 들면:

```text
[Server]
Damage 검증
        ↓
HealthComponent.CurrentHP 변경
        ↓
Replication

[Client]
CurrentHP 갱신
        ↓
OnRep_CurrentHP
        ↓
OnHealthChanged Delegate
        ↓
Local HUD Widget
```

여기서 UI가 Server RPC나 Network Packet을 직접 이해할 필요가 없다.

```text
Network Layer
→ Client State 갱신

Presentation
→ State Change Event를 표시
```

로 책임을 분리한다.

## RPC와 함께 사용할 때

예:

```text
Client
Fire Input
        ↓
Server RPC
        ↓
Server
Hit / Damage 검증
        ↓
CurrentHP 변경
        ↓
Property Replication
        ↓
All Relevant Clients
```

RPC는 **요청/Event**, Replication은 **결과 State**를 담당한다.

이 조합이 Client-Server Gameplay의 기본 흐름이다.

## 복제 헤더와 선언 오류

`FLifetimeProperty`의 선언에서 C4099가 발생하면 진단에 나온 `class`·`struct` 표기가 실제 선언과 일치하는지 먼저 본다. 이런 선언 문제는 복제 동작과 구분해 [빌드 오류를 읽는 방법](../2026-07-17/C++%20컴파일%20오류를%20읽는%20방법.md)으로 진단한다.

`DOREPLIFETIME` 계열 매크로를 사용하는 소스에는 `Net/UnrealNetwork.h`를 포함한다.

## 정리

- Replicated Property는 Server에서 Client로 Authoritative State를 전달한다.
- Actor Property Replication을 사용하려면 Actor 자체의 Replication도 활성화되어 있어야 한다.
- `GetLifetimeReplicatedProps / DOREPLIFETIME`은 단순 Instance 변수 등록보다 **Class Replication Rule/Layout 구성**으로 이해하는 것이 정확하다.
- Engine의 `FRepLayout`은 Type별 Replicated Property Layout을 공유하고, 실제 Object/Connection State는 이를 기준으로 관리된다.

## 추가로 확인할 내용

- `COND_OwnerOnly` 적용 전/후 Client별 수신 비교
- Server 변경 시 Shared Handler와 Client OnRep 호출 로그 비교
- Actor Relevancy가 Property Replication 범위에 미치는 영향 확인

## 관련 문서

- [Client-Server Architecture](Client-Server%20Architecture와%20서버%20권한.md)
- [RPC: Server / Client / NetMulticast](RPC%20Server%20Client%20NetMulticast.md)
- [Gameplay State와 UI Synchronization](../../../08/TIL/2026-08-21/Gameplay%20State와%20UI%20Synchronization.md)

## 참고 자료

- [Epic Games - Replicate Actor Properties](https://dev.epicgames.com/documentation/en-us/unreal-engine/replicate-actor-properties-in-unreal-engine)
- [Epic Games - FRepLayout](https://dev.epicgames.com/documentation/unreal-engine/API/Runtime/Engine/FRepLayout)
