# Delegate Signature와 Callback

## 연결되는 개념

`Unreal Delegate의 기본 구조`에서 `DECLARE_DELEGATE`, `DECLARE_MULTICAST_DELEGATE` 같은 매크로로 Delegate를 선언했지만, 매개변수가 없는 가장 단순한 형태만 다뤘다. 여기서는 Delegate가 **특정 함수 시그니처(매개변수, 반환값)를 강제하는 방식**을 정리했다.

## 개념과 원리

Delegate는 "아무 함수나" 담을 수 있는 것이 아니라, 선언 시점에 정해진 **시그니처(매개변수 타입과 개수, 반환 타입)와 정확히 일치하는 함수만** 바인딩할 수 있다.

```cpp
DECLARE_DELEGATE_OneParam(FOnDamageTaken, float); // float 하나를 매개변수로 받는 함수만 가능

FOnDamageTaken OnDamageTaken;

void HandleDamage(float Amount) { /* ... */ } // 시그니처 일치, 바인딩 가능
void HandleDamage(int32 Amount) { /* ... */ } // 시그니처 불일치, 바인딩 불가
```

## 매개변수 개수에 따른 매크로

Unreal Delegate 매크로는 매개변수 개수에 따라 이름이 달라진다.

```cpp
DECLARE_DELEGATE(FSimpleDelegate);                            // 매개변수 없음
DECLARE_DELEGATE_OneParam(FOnDamage, float);                  // 매개변수 1개
DECLARE_DELEGATE_TwoParams(FOnHit, AActor*, float);           // 매개변수 2개
DECLARE_MULTICAST_DELEGATE_OneParam(FOnDied, AActor*);        // Multicast + 매개변수 1개
```

- `함수의 선언·정의·호출`에서 다룬 "선언과 정의는 반환 타입/매개변수 타입/개수가 일치해야 한다"는 원칙이 여기서도 그대로 적용된다. 다만 대상이 일반 함수가 아니라 Delegate와 그것에 바인딩되는 함수 사이의 관계라는 점이 다르다.

## 왜 시그니처를 강제하는가

Delegate가 실행(`Execute`/`Broadcast`)될 때, 실제로는 등록된 함수에 정해진 인자를 넘겨서 호출하는 것이다.

```cpp
// 위 float 오버로드의 시그니처를 명시해 등록한 뒤 호출한다.
OnDamageTaken.BindStatic(static_cast<void (*)(float)>(&HandleDamage));
OnDamageTaken.ExecuteIfBound(10.0f);
```

만약 시그니처가 강제되지 않는다면, `Execute(10.0f)`로 호출했는데 바인딩된 함수가 `(AActor*, float)`를 요구하는 상황이 생길 수 있고, 이 경우 어떤 값을 어떻게 채워 넣을지 알 수 없는 문제가 생긴다. 컴파일 타임에 시그니처를 고정해두면, `함수의 선언·정의·호출`에서 다룬 타입 체크와 마찬가지로 이런 불일치를 컴파일 에러로 미리 잡을 수 있다.

## Callback과 Signature의 관계

`이벤트와 함수의 차이`에서 Callback을 "나중에 실행될 함수를 미리 등록해두는 것"이라고 정리했다. Signature는 그 등록 과정에서 **"어떤 형태의 콜백만 등록 가능한가"**를 결정하는 계약이다.

```text
Delegate 선언 (Signature 확정)
        │  "이 이벤트는 항상 float 값 하나와 함께 발생한다"
        ▼
Callback 등록 (Bind/Add)
        │  Signature와 일치하는 함수만 등록 가능
        ▼
실행 (Execute/Broadcast)
        │  Signature에 맞는 실제 인자를 콜백에 전달
```

## 실수하기 쉬운 지점

- Delegate를 선언할 때의 매개변수 타입과, 실제로 `Broadcast`할 때 넘기는 값의 타입이 암묵적 변환이 가능해서 컴파일은 되지만 의도와 다른 값이 전달되는 경우(예: `int32`로 선언했는데 `float` 값을 넘겨서 소수점이 잘리는 경우).
- 매개변수가 많아질수록 순서를 착각하기 쉽다. `DECLARE_DELEGATE_TwoParams(FOnHit, AActor*, float)`처럼 선언했다면 바인딩하는 함수도 정확히 같은 순서(`AActor*` 다음 `float`)로 매개변수를 받아야 한다.

## 정리

- Delegate는 선언 시점에 매개변수 개수와 타입(Signature)이 고정되며, 그 시그니처와 정확히 일치하는 함수만 바인딩할 수 있다.
- 매크로 이름(`_OneParam`, `_TwoParams` 등)이 매개변수 개수를 나타낸다.
- Signature를 강제하는 이유는 `Execute`/`Broadcast` 시점에 어떤 값을 어떤 형태로 전달할지 컴파일 타임에 명확히 하기 위함이다.

## 관련 개념

- [Unreal Delegate의 기본 구조](../../../07/TIL/2026-07-31/Unreal%20Delegate%EC%9D%98%20%EA%B8%B0%EB%B3%B8%20%EA%B5%AC%EC%A1%B0.md)
- [함수의 선언 · 정의 · 호출 (시그니처 일치 원칙)](../../../07/TIL/2026-07-13/%ED%95%A8%EC%88%98%EC%9D%98%20%EC%84%A0%EC%96%B8%20%C2%B7%20%EC%A0%95%EC%9D%98%20%C2%B7%20%ED%98%B8%EC%B6%9C.md)
- [이벤트와 함수의 차이 (Callback)](../../../07/TIL/2026-07-31/%EC%9D%B4%EB%B2%A4%ED%8A%B8%EC%99%80%20%ED%95%A8%EC%88%98%EC%9D%98%20%EC%B0%A8%EC%9D%B4.md)
- DECLARE_DELEGATE_XxxParam 매크로 계열
