# AddDynamic과 Dynamic Delegate

## 궁금했던 점

`AddDynamic`, `BlueprintAssignable`, `Dynamic Delegate`를 전부 같은 의미로 뭉뚱그렸다가, 각각 "C++ Binding 방식", "Blueprint 노출 정책", "Delegate Type"이라는 서로 다른 것을 가리킨다는 것을 확인했다.

## 개념과 동작 방식

```text
Dynamic Multicast Delegate 선언
        ↓
AddDynamic으로 C++ Callback 등록
        ↓
UFUNCTION 필요 (Reflection에서 찾을 수 있어야 함)
        ↓
Reflection 기반 Binding (Function Name 사용)
        ↓
Lambda는 직접 Binding 불가
```

`AddDynamic()`은 Dynamic Multicast Delegate에 C++ UObject Member Function을 등록하는 방식이다.

```cpp
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnHealthChanged, float, NewHealth);

UPROPERTY(BlueprintAssignable)
FOnHealthChanged OnHealthChanged;

UFUNCTION()
void HandleHealthChanged(float NewHealth);

OnHealthChanged.AddDynamic(this, &AMyCharacter::HandleHealthChanged);
```

역할을 분리하면:

```text
DECLARE_DYNAMIC_MULTICAST_DELEGATE → Delegate Type
AddDynamic                          → C++에서 Callback 등록
BlueprintAssignable                 → Blueprint에서 이 Delegate Property에 Event 연결 허용
```

**왜 UFUNCTION이 필요한가**: Dynamic Delegate는 Reflection 기반으로 Function Name을 사용해 호출하는 구조다. `AddDynamic()`의 내부 구현(`__Internal_AddDynamic`)은 Member Function Pointer를 Compile-time Type Safety 검사에 쓰고, 실제 Dynamic Binding 정보로는 Function Name(FName)을 사용한다. 그래서 "AddUObject = 주소, AddDynamic = 이름"으로 지나치게 단순화하기보다, "Native Delegate는 Native C++ Binding 중심, Dynamic Delegate는 UObject Reflection + Function Name 기반 Binding"이라고 이해하는 것이 정확하다. Callback이 Reflection에서 찾을 수 있어야 하므로 `UFUNCTION()`이 필요하다.

## 코드 예시

**Lambda를 직접 넣을 수 없는 이유**
```cpp
OnHealthChanged.AddDynamic(this, [](float Value) { }); // 불가능
```
Dynamic Binding은 "UObject Instance + Reflection에서 찾을 수 있는 Member Function"을 요구한다. Lambda는 UCLASS의 UFUNCTION Member Function이 아니므로 등록할 수 없다. Lambda가 필요하면 Native Delegate + `AddLambda`, 또는 Timer의 `TFunction`/`FTimerDelegate` 같은 다른 구조를 쓴다.

**해제**
```cpp
OnHealthChanged.RemoveDynamic(this, &AMyCharacter::HandleHealthChanged);
```
같은 Object/Function Pair를 지정해서 제거한다. 일반 Native Multicast의 `FDelegateHandle` 기반 제거와 API가 다르다는 것보다 중요한 것은, 등록(이 Callback이 유효해야 하는 기간)과 해제(더 이상 반응하지 않아야 하는 시점)를 함께 설계해야 한다는 점이다.

## 언제 사용하는가

### BlueprintAssignable을 붙일지 말지
Dynamic Delegate라고 해서 반드시 `BlueprintAssignable`을 붙여야 하는 것은 아니다. `AddDynamic`(C++ Binding)과 `BlueprintAssignable`(Blueprint 노출)은 별도 축이므로, Blueprint에 공개할 필요가 없다면 Dynamic Multicast Delegate에 C++ `AddDynamic` Binding만 걸고 `BlueprintAssignable`은 생략할 수 있다.

### AddDynamic vs AddUniqueDynamic
동일한 Object/Function Pair가 여러 번 등록되는 것을 막고 싶다면 `AddUniqueDynamic()`을 검토할 수 있다. 다만 이것을 "중복 문제의 해결책"으로만 쓰면 Lifecycle 설계 오류를 숨길 수 있다. 예를 들어 `NativeConstruct`가 여러 번 불려서 매번 `AddDynamic`이 실행되는 상황이라면, `AddUniqueDynamic`으로 증상만 막기 전에 "왜 Binding 함수가 여러 번 실행되는가"와 "어디서 Unbind해야 하는가"를 먼저 확인해야 한다.

## 헷갈리기 쉬운 부분

- Callback 함수에 `UFUNCTION()`을 빠뜨리는 것 — Dynamic Callback은 Reflection 등록이 필수다.
- Delegate 선언의 Signature와 Callback 함수의 Signature가 맞지 않는 것.
- `BlueprintAssignable`을 Dynamic Delegate 선언 자체로 착각하는 것 — 노출 정책일 뿐 Delegate Type이 아니다.
- `AddDynamic`이 알아서 Lifecycle까지 관리해준다고 가정하는 것 — Binding 방식과 "언제 해제할 것인가"는 별개 문제다.
- 중복 등록 증상을 `AddUniqueDynamic`으로만 덮고, 왜 중복 등록이 발생했는지 원인을 찾지 않는 것.

## 정리

`AddDynamic()`은 Dynamic Multicast Delegate에 Reflection 기반으로 UObject Member Function을 등록하는 C++ Binding 방식이며, Callback은 반드시 `UFUNCTION()`이어야 하고 Lambda는 직접 등록할 수 없다. `BlueprintAssignable`(Blueprint 노출)과 `AddDynamic`(C++ Binding)은 서로 다른 축이므로 하나가 다른 하나를 자동으로 결정하지 않는다.

## 관련 문서

- [Unreal Delegate의 기본 구조](../../../07/TIL/2026-07-31/Unreal%20Delegate%EC%9D%98%20%EA%B8%B0%EB%B3%B8%20%EA%B5%AC%EC%A1%B0.md)
- [UFUNCTION과 함수 Reflection](../../../07/TIL/2026-07-28/UFUNCTION%EA%B3%BC%20%ED%95%A8%EC%88%98%20Reflection.md)

## 참고 자료

- https://dev.epicgames.com/documentation/unreal-engine/delegates
