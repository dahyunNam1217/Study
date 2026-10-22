# Pointer와 Reference

## 궁금했던 점

Unreal에서 UObject를 가리키는 멤버를 만들 때 Raw Pointer, `TObjectPtr`, `TWeakObjectPtr`, `TSoftObjectPtr` 중 무엇을 써야 하는지 판단 기준이 필요해서 정리했다.

## 개념과 동작 방식

일반 C++ Pointer는 주소값을 저장하며 `nullptr` 가능, 재대입 가능, 역참조 필요라는 특징을 가진다. Reference는 기존 객체에 Binding되는 alias로 반드시 초기화 시 대상이 필요하고 rebind되지 않는다.

```cpp
int Value = 10;
int* Ptr = &Value;   // 주소 저장, nullptr 가능
int& Ref = Value;     // alias, Ref = Other는 대상 변경이 아니라 값 대입
```

두 방식 모두 원본 객체의 Lifetime이 끝나면 Dangling 문제가 생긴다. Unreal의 UObject는 Garbage Collection이 메모리를 관리하므로, 이 Lifetime 문제를 목적별로 다르게 다루기 위해 Raw Pointer 외에 `TObjectPtr`, `TWeakObjectPtr`, `TSoftObjectPtr`가 별도로 제공된다.

## 코드 예시

```cpp
// 지속 보관 + GC 추적이 필요한 Strong Reference
UPROPERTY()
TObjectPtr<UHealthComponent> HealthComponent;

// 대상 Lifetime을 늘리지 않는 non-owning 참조/캐시
TWeakObjectPtr<AActor> CachedTarget;
if (AActor* Target = CachedTarget.Get())
{
    Target->DoSomething();
}

// Asset을 즉시 Load하지 않고 필요할 때 Load
UPROPERTY(EditDefaultsOnly)
TSoftObjectPtr<UNiagaraSystem> NiagaraSystem;
```

## 언제 사용하는가

| 목적 | 선택 |
|---|---|
| Local Variable / Parameter / 단기 참조 | `UObjectType*` Raw Pointer |
| UCLASS/USTRUCT의 지속적인 GC-tracked Reference | `UPROPERTY() TObjectPtr<T>` |
| 대상이 사라질 수 있는 non-owning 참조/캐시 | `TWeakObjectPtr<T>` |
| Asset을 Hard Load하지 않고 필요 시 Load | `TSoftObjectPtr<T>` |

### Raw Pointer를 쓰는 경우
함수 Parameter나 Local Variable처럼 짧게 쓰고, GC의 지속적인 Strong Reference가 될 필요가 없을 때. "Raw Pointer를 가지고 있다"가 "GC가 이 때문에 객체를 살려둔다"는 뜻은 아니다.

### TObjectPtr(UPROPERTY)를 쓰는 경우
UObject가 다른 UObject를 지속적으로 자신의 상태로 보관하고, GC/Serialization/Replication과 연결되어야 할 때. `TObjectPtr` 자체가 아니라 `UPROPERTY`로 표시된 경우에 GC Strong Reference로 동작한다는 점이 핵심이다.

### TWeakObjectPtr를 쓰는 경우
대상이 언제든 파괴될 수 있고, 그 참조 때문에 대상의 Lifetime을 늘리고 싶지 않을 때(Cache, 지연 Callback, Lambda Capture 등). 사용 전 `Get()`으로 유효성을 확인해야 한다.

### TSoftObjectPtr를 쓰는 경우
"객체가 사라질 수 있으니까"가 아니라 "이 Asset을 지금 메모리에 올려야 하는가, 필요할 때 Load할 것인가"가 판단 기준이다.

## 선택 흐름

```text
단순 함수 Parameter / Local Variable인가?
→ Raw Pointer

UCLASS/USTRUCT Member로 지속 보관하며 GC/Serialization 추적이 필요한가?
→ UPROPERTY TObjectPtr

대상을 살려두지 않고 사라질 수 있는 Object를 관찰하는가?
→ TWeakObjectPtr

Asset Hard Dependency를 피하고 필요 시 Load하려는가?
→ TSoftObjectPtr
```

## 실제로 자주 나오는 오해

"Object가 Destroy될 수 있으니까 무조건 Soft Pointer를 써야 한다"는 판단은 정확하지 않다. `TSoftObjectPtr`의 질문은 대상의 생존 여부가 아니라 **이 Asset을 지금 메모리에 올려야 하는가, 필요할 때 Load할 것인가**이다. 대상 UObject의 생존 여부가 문제라면 `TWeakObjectPtr`가 더 맞는 도구다.

또한 `unique_ptr`/`shared_ptr` 같은 일반 C++ 스마트 포인터의 소유권 모델을 그대로 가져오면 안 된다. `UPROPERTY TObjectPtr`는 C++ RAII 방식으로 `delete`를 수행하는 Owner가 아니라, Garbage Collector가 참조 여부를 추적하는 Strong Reference일 뿐이다.

## 헷갈리기 쉬운 부분

- Unreal UObject Pointer를 전부 `UPROPERTY`로 선언해야 한다고 단정하는 것 — Local/Parameter의 짧은 참조는 Raw Pointer로 충분하다.
- `TObjectPtr`을 쓰기만 하면 GC Strong Reference가 된다고 착각하는 것 — `UPROPERTY`로 표시되어야 한다.
- 일반 C++ 스마트 포인터(`unique_ptr`/`shared_ptr`)의 소유권 모델을 Unreal GC Pointer에 그대로 적용하는 것 — `TObjectPtr`는 delete를 수행하는 Owner가 아니라 GC가 추적하는 Strong Reference다.

## 정리

Pointer/Reference 선택은 소유권 하나로 설명되지 않는다. "얼마나 오래 보관하는가, GC가 따라가야 하는가, 대상이 사라질 수 있는가, Asset을 지금 Load해야 하는가"라는 네 질문으로 판단한다.

## 관련 문서

- [함수의 데이터 전달 방식](함수의%20데이터%20전달%20방식.md)

## 참고 자료

- https://dev.epicgames.com/documentation/en-us/unreal-engine/unreal-object-handling-in-unreal-engine
