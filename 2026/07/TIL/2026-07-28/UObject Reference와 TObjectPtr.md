# UObject Reference와 TObjectPtr

## 연결되는 개념

`Pointer와 Reference`에서는 일반 C++ Pointer Lifetime을 정리했고, `UPROPERTY와 Property System`에서는 reflected UObject Reference가 GC Reference Graph에 참여할 수 있다는 점을 다뤘다.

Object Pointer는 다음 질문을 기준으로 구분해 볼 수 있다.

```text
1. 이 Reference가 대상을 계속 살아 있게 해야 하는가?
2. GC가 이 Member Reference를 추적해야 하는가?
3. 대상이 언제든 사라질 수 있는 Non-owning 관계인가?
4. 아직 Load되지 않은 Asset을 Path로 참조해야 하는가?
```

기존의:

```text
UObject 멤버 포인터
→ 무조건 UPROPERTY
```

라는 규칙은 제거한다.

> 참고  
> Epic Games - Object Pointers  
> https://dev.epicgames.com/documentation/unreal-engine/object-pointers-in-unreal-engine  
>
> Epic Games - Unreal Object Handling  
> https://dev.epicgames.com/documentation/en-us/unreal-engine/unreal-object-handling-in-unreal-engine

## 가장 먼저 Ownership/Lifetime 의도를 결정한다

Pointer Type 선택은 문법 문제가 아니라 Reference Semantics 문제다.

```text
Persistent Strong Reference
→ 대상이 살아 있어야 함

Weak Reference
→ 대상 Lifetime을 소유하지 않음

Soft Reference
→ Asset을 당장 Load하지 않음

Local Raw Pointer
→ 짧은 Scope에서만 사용
```

같은 목적을 먼저 정한다.

## Raw UObject Pointer: Local / Short-lived Reference

```cpp
AActor* Target =
    GetOwner();
```

함수 Local Variable이나 Parameter처럼 **짧은 실행 Scope에서만 사용하는 Reference**는 Raw Pointer가 자연스럽다.

Epic Object Pointer 가이드도:

```text
Local Variable
Parameter
Short-lived non-UPROPERTY field use case
→ T* Raw Pointer
```

를 일반적인 선택으로 안내한다.

예:

```cpp
void UMyComponent::HandleTarget(
    AActor* Target)
{
    if (!IsValid(Target))
    {
        return;
    }

    // 이 함수 Scope 안에서만 사용
}
```

이 Reference가 대상 Object의 Lifetime을 소유하지 않는다면 Persistent Strong Member로 바꿀 이유가 없다.

## UPROPERTY TObjectPtr: Persistent GC-tracked Strong Reference

```cpp
UPROPERTY()
TObjectPtr<UHealthComponent>
    HealthComponent;
```

Epic 문서상 `TObjectPtr<T>`는 `UPROPERTY`로 표시되었을 때:

```text
GC가 추적
Target Object를 Reachable하게 유지
Serialization 지원
Replication 지원
```

하는 Strong UObject Reference로 사용할 수 있다.

GC의 강한 참조 효과는 해당 속성을 가진 객체가 도달 가능한 동안 적용된다. 이 타입을 일반 `UPROPERTY()`로 선언하는 것만으로 복제가 켜지지는 않는다. 실제 복제에는 속성 지정자, 복제 등록 및 소유 Actor나 서브오브젝트의 복제 설정이 필요하다.

중요:

```text
TObjectPtr 자체
≠ 항상 GC-safe Strong Reference

UPROPERTY-marked TObjectPtr
→ GC-tracked Strong Reference
```

이다.

## TObjectPtr를 언제 사용하는가

대표:

```text
UCLASS/USTRUCT의 지속 Member
GC가 추적해야 함
Serialization/Replication이 필요할 수 있음
Owner Object가 살아 있는 동안
Target도 Reference 관계로 유지해야 함
```

예:

```cpp
UPROPERTY(VisibleAnywhere)
TObjectPtr<UHealthComponent>
    HealthComponent;
```

```cpp
UPROPERTY(EditDefaultsOnly)
TObjectPtr<UNiagaraSystem>
    HitEffect;
```

단, Asset Reference는 Load Dependency 목적에 따라 `TSoftObjectPtr`가 더 적절할 수도 있다.

## TWeakObjectPtr: 사라질 수 있는 Object를 관찰

```cpp
TWeakObjectPtr<AActor>
    CachedTarget;
```

Weak Pointer는 Target을 GC로부터 살아 있게 만들지 않는다.

용도:

```text
Non-owning Cache
Target이 언제든 Destroy될 수 있음
Reference 때문에 Lifetime을 연장하고 싶지 않음
```

사용:

```cpp
if (AActor* Target =
    CachedTarget.Get())
{
    Target->DoSomething();
}
```

또는:

```cpp
if (CachedTarget.IsValid())
{
}
```

예:

```text
최근 공격 대상
UI가 관찰하는 World Actor
Registry Cache
선택 Target
```

처럼 Target의 존재가 Optional한 관계에 적합하다.

## TSoftObjectPtr: Asset을 Lazy Load

```cpp
UPROPERTY(EditDefaultsOnly)
TSoftObjectPtr<UNiagaraSystem>
    RareEffect;
```

Soft Pointer는 Asset Path를 추적하며 대상 Asset을 Hard Reference처럼 항상 Load시키지 않는다.

용도:

```text
조건부로 사용하는 대형 Asset
미리 Load할 필요 없음
Hard Asset Dependency를 피하고 싶음
Async/Synchronous On-demand Load
```

이것은:

```text
TWeakObjectPtr
→ 현재 메모리의 UObject Lifetime 관찰

TSoftObjectPtr
→ Asset Path / Loading Dependency
```

라는 차이가 있다.

## Pointer 비교표

| 형태 | Target을 GC로 유지 | On-demand Asset Load | 대표 목적 |
|---|---:|---:|---|
| `T*` | X | X | Local/Parameter/Short-lived |
| `UPROPERTY TObjectPtr<T>` | O | X | Persistent Strong UObject Member |
| `TWeakObjectPtr<T>` | X | X | Non-owning UObject Observation |
| `TSoftObjectPtr<T>` | X | O | Soft Asset Reference |
| `TStrongObjectPtr<T>` | O | X | non-UObject Owner에서 Strong Reference가 필요한 특수 경우 |

`TStrongObjectPtr`는 별도 용도가 있으며 UObject Member의 일반적인 대체재로 사용하지 않는다.

## Actor는 별도의 Lifecycle도 가진다

Strong Reference가 있다고:

```text
Actor가 Destroy()된 뒤에도
Gameplay Actor로 정상 사용 가능
```

한 것은 아니다.

Actor Destroy와 UObject GC는 다른 Lifecycle 단계다.

```text
Actor Destroy 요청
        ↓
Gameplay/World에서 제거되는 상태
        ↓
나중에 UObject Memory GC
```

따라서 World Actor Reference는:

```text
Pointer Type
+
IsValid / Actor Lifecycle
```

을 함께 판단해야 한다.

## "GC로 보호해야 한다"는 표현도 Ownership을 본다

예:

```cpp
AActor* OtherActor
```

를 Overlap Callback Parameter로 받았다고 해서:

```text
함수 동안 안전하려면
즉시 UPROPERTY Member에 저장해야 한다.
```

가 아니다.

그 순간 Callback Argument로 사용하고 버린다면 Raw Pointer로 충분하다.

반대로 다음 Frame/Timer/Delegate 이후에도 저장해두려면:

```text
대상을 계속 살아 있게 해야 하나?
        ↓
Yes → Strong Reference 후보

No, 사라질 수 있음
→ Weak Reference 후보
```

를 결정한다.

## Timer/Lambda와 Pointer Lifetime

```cpp
TWeakObjectPtr<AActor> WeakTarget =
    Target;

GetWorldTimerManager()
    .SetTimerForNextTick(
        [WeakTarget]()
        {
            if (AActor* Actor =
                WeakTarget.Get())
            {
                Actor->DoSomething();
            }
        }
    );
```

Callback이 나중에 실행되는 구조에서는 대상 Object가 그 사이 Destroy/GC될 가능성을 생각해야 한다.

따라서 Lambda Capture에서도:

```text
Strong하게 살려야 하나?
Weak하게 관찰할까?
```

를 결정한다.

## 참조 유형 선택 기준

```text
Reference가 함수 안에서만 필요한가?
        ↓ Yes
Raw T*

아니면 Member로 오래 보관?
        ↓

Target Lifetime을 유지해야 하는가?
        ↓ Yes
UPROPERTY TObjectPtr

No
        ↓
현재 메모리 Object를 관찰?
→ TWeakObjectPtr

Asset을 Load 전부터 Path로 참조?
→ TSoftObjectPtr
```

## 정리

- UObject Pointer라고 해서 모든 Pointer를 `UPROPERTY()` Member로 만들 필요는 없다.
- Local/Parameter/짧은 참조에는 Raw `T*`를 사용할 수 있다.
- `TObjectPtr`는 `UPROPERTY`로 표시되었을 때 GC-safe Strong Reference로 사용한다.
- `TWeakObjectPtr`는 대상 Lifetime을 연장하지 않는 Non-owning Reference다.

## 관련 개념

- C++ Pointer
- UObject Lifecycle
- [UPROPERTY](../2026-07-27/UPROPERTY와%20Property%20System.md)
- GC
- [IsValid](../../../08/TIL/2026-08-12/IsValid,%20nullptr,%20Guard%20Clause.md)
- Asset Loading

## 추가로 확인할 내용

- 프로젝트 UObject Member를 Strong / Weak / Soft / Local로 분류
- Target Destroy 후 Weak Pointer 상태 확인
- Hard Asset Reference와 Soft Reference Load 차이 실측
