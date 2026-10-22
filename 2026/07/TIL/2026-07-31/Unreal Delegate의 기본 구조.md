# Unreal Delegate의 기본 구조

## 궁금했던 점

Delegate를 "Single / Multicast / Dynamic"이라는 세 종류로 외우다가, 실제로는 서로 다른 두 개의 축(몇 개의 Callback을 가지는가, Reflection 기반인가)이 조합된 것이라는 걸 확인했다.

## 개념과 동작 방식

Delegate는 나중에 실행할 함수 호출을 보관하는 Unreal의 Type-safe Callback 객체다.

```cpp
DECLARE_DELEGATE(FOnFire);
FOnFire OnFire;
OnFire.BindUObject(this, &AMyActor::HandleFire);
OnFire.ExecuteIfBound();
```

"함수 포인터 변수"라기보다 "어떤 Signature의 Callable을 어떤 Object와 함께 나중에 호출할 수 있도록 저장하는 구조"로 이해하는 것이 정확하다.

Delegate 종류는 서로 독립된 두 축으로 나뉜다.

```text
축 1. Cardinality — 몇 개의 Callback을 가지는가?
     Single-cast / Multicast

축 2. Reflection — Reflection 기반인가?
     Native / Dynamic
```

두 축을 섞으면 `Multicast`와 `Dynamic`이 배타적인 종류처럼 보이지만, 실제로는 `Dynamic Multicast Delegate`처럼 동시에 존재할 수 있다.

## 코드 예시

### 축 1: Single-cast vs Multicast

```cpp
// Single-cast: 하나의 Callback, 새 Bind가 기존 것을 교체
DECLARE_DELEGATE(FOnFire);
OnFire.BindUObject(this, &AMyActor::HandleFire);
OnFire.ExecuteIfBound();

// Multicast: 여러 Callback을 Invocation List에 등록
DECLARE_MULTICAST_DELEGATE(FOnCharacterDied);
OnCharacterDied.AddUObject(this, &AMyGameMode::HandleCharacterDied);
OnCharacterDied.Broadcast();
```

Multicast는 여러 Listener(GameMode, Audio System, Statistics System 등)를 등록할 수 있지만, **Broadcast 순서는 보장되지 않는다.** "Listener A가 먼저 실행돼야 B가 정상 동작한다" 같은 의존성을 기대하면 안 된다.

### 축 2: Native vs Dynamic

```cpp
// Native: 일반 DECLARE_DELEGATE 계열, AddLambda 등 Native Binding API 사용 가능
DECLARE_MULTICAST_DELEGATE(FOnCharacterDied);
OnCharacterDied.AddLambda([](){ /* ... */ });

// Dynamic: Reflection 기반, UObject/UFUNCTION과 연동되고 직렬화 가능
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnHealthChanged, float, NewHealth);
```

## 두 축의 조합

| Cardinality \ Reflection | Native | Dynamic |
|---|---|---|
| Single-cast | `DECLARE_DELEGATE` | `DECLARE_DYNAMIC_DELEGATE` |
| Multicast | `DECLARE_MULTICAST_DELEGATE` | `DECLARE_DYNAMIC_MULTICAST_DELEGATE` |

"Dynamic"은 "Single/Multicast와 같은 레벨의 세 번째 종류"가 아니라, Multicast와 동시에 성립할 수 있는 별도 축이다.

## 언제 사용하는가

### Single-cast를 쓰는 경우
"이 작업을 수행할 대상은 하나다"라는 의미가 맞을 때.

### Multicast를 쓰는 경우
여러 Listener가 독립적으로 반응해야 할 때. 단, 실행 순서에 의존하는 로직을 넣지 않는다.

### Native를 쓰는 경우
C++ 내부에서만 쓰고, Lambda/Native Binding(`AddUObject`, `AddLambda`)이 중요할 때.

### Dynamic을 쓰는 경우
Blueprint/Reflection/Serialization 연동이 필요할 때. `AddDynamic()`으로 등록하려면 대상 함수가 `UFUNCTION`이어야 한다.

### BlueprintAssignable은 또 다른 축

```cpp
UPROPERTY(BlueprintAssignable)
FOnHealthChanged OnHealthChanged;
```

`BlueprintAssignable`은 Delegate Property를 Blueprint에서 Binding 가능하게 **노출**하는 Property Specifier이지, Delegate의 종류가 아니다.

```text
Dynamic 여부         = Delegate Type의 Reflection 특성
Multicast 여부       = Listener 개수 구조
BlueprintAssignable  = 그 Delegate Property를 Blueprint에 어떻게 노출할지
```

따라서 `BlueprintAssignable ↔ AddDynamic`을 반드시 한 쌍으로 외우지 않는다. C++에서 Dynamic Multicast Delegate를 `AddDynamic()`으로 등록하는 것과, Blueprint 그래프에서 그 Property에 Event를 연결하는 것은 각각 별도로 필요한 설정이다.

### 선택 순서
```text
1. Single / Multicast 결정
2. Native / Dynamic 결정
3. Blueprint 노출 여부 결정
```

## 헷갈리기 쉬운 부분

- Multicast Delegate의 `Broadcast()` 호출 순서에 의존하는 로직을 작성하는 것.
- `Dynamic`을 `Single`/`Multicast`와 같은 층위의 세 번째 선택지로 취급하는 것 — 실제로는 별도 축이라 조합된다.
- `BlueprintAssignable`이 붙으면 자동으로 Dynamic이 된다거나, Dynamic이면 자동으로 Blueprint에 노출된다고 착각하는 것.
- Event(설계 개념)와 Delegate(구현 메커니즘)를 동일시하는 것 — 모든 Delegate가 반드시 Domain Event일 필요는 없다(예: `TimerDelegate`는 Timer가 실행할 Callback일 뿐이다).

## 정리

Unreal Delegate는 Cardinality(Single-cast/Multicast)와 Reflection(Native/Dynamic)이라는 서로 독립된 두 축으로 나뉘며, `BlueprintAssignable`은 그와 별개인 Blueprint 노출 정책이다. 선택은 "몇 명이 반응하는가 → Reflection이 필요한가 → Blueprint에 노출할 것인가" 순서로 한다.

## 관련 문서

- [이벤트와 함수의 차이](이벤트와%20함수의%20차이.md)
- [UFUNCTION과 함수 Reflection](../2026-07-28/UFUNCTION과%20함수%20Reflection.md)

## 참고 자료

- https://dev.epicgames.com/documentation/unreal-engine/delegates
- https://dev.epicgames.com/documentation/en-us/unreal-engine/multicast-delegates-in-unreal-engine
