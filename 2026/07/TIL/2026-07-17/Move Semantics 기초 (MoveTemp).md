# Move Semantics 기초 (MoveTemp)

## 궁금했던 점

"MoveTemp를 호출하면 데이터가 이동한다"고 단순화했다가, 실제로는 Value Category를 바꿔서 Overload Resolution이 Move Constructor를 선택하게 만드는 도구라는 것을 확인하며 정리했다.

## 개념과 동작 방식

이름을 가진 객체를 가리키는 표현식(`Data`)은 lvalue다. Move Constructor는 보통 rvalue reference(`T&&`)를 받으므로, lvalue를 그대로 넘기면 선택되지 않는다.

```text
lvalue (Data)
→ MoveTemp(Data)
→ xvalue로 취급 가능한 표현식
→ Overload Resolution에서 Move Constructor/Assignment 후보가 됨
→ 그 타입의 Move Operation이 실제 Resource를 이전
```

`MoveTemp` 자체는 실제로 데이터를 옮기지 않는다. Reference를 rvalue reference로 Cast할 뿐이며, 실제 이동은 선택된 타입의 Move Constructor/Move Assignment가 수행한다. Unreal의 `MoveTemp`는 `std::move`와 대응하지만, rvalue나 const 객체에 대한 효과 없는 호출을 컴파일 단계에서 더 엄격하게 잡아낸다.

## 코드 예시

```cpp
TArray<int32> A = {1, 2, 3};
TArray<int32> B = MoveTemp(A); // A는 lvalue -> xvalue로 취급 -> Move Constructor 후보

// 함수 전달에서 사용
void SetData(TArray<int32> InData)
{
    Data = MoveTemp(InData); // InData는 이미 함수 내부의 독립된 값
}

// 호출자 관점: "Values의 기존 내용은 이후 필요 없다"는 의도 표현
TArray<int32> Values = BuildValues();
SetData(MoveTemp(Values));
```

`MoveTemp`는 `const` lvalue를 거부한다. `std::move`는 `const T&&`로 변환할 수 있지만, 일반적인 `T&&` 이동 생성자에는 바인딩할 수 없어 복사가 선택될 수 있다.

```cpp
const TArray<int32> Data = {1, 2, 3};
// MoveTemp(Data)를 넘겨도 const라서 일반적인 Move Operation과 맞지 않음
```

Unreal의 `MoveTemp`는 이런 효과 없는 호출을 `std::move`보다 엄격하게 컴파일 단계에서 걸러내도록 설계되어 있다.

## 언제 사용하는가

### MoveTemp를 쓰는 경우
이름 있는 lvalue이고, 이후 Source의 기존 값을 더 이상 필요로 하지 않으며, 대상 타입이 Move Operation을 제공할 때. `const` 객체에는 MoveTemp를 쓰기 어렵다 — Move는 보통 Source 내부 상태를 변경해서 Resource를 이전하는데, `const`는 수정할 수 없기 때문이다.

### MoveTemp를 쓰지 않아도 되는 경우
Copy가 실제 Bottleneck이 아니거나, 이후에도 Source의 값을 계속 사용해야 하거나, 대상 타입이 Move에 이점이 없을 때. "최적화처럼 보여서" 습관적으로 붙이는 것은 지양한다.

### Move 후 원본을 다시 쓰려는 경우
"Move 후에는 절대 건드리면 안 된다"가 아니라 "이 타입이 Move된 뒤 어떤 상태를 보장하는가"를 확인해야 한다. 표준 라이브러리 타입은 일반적으로 moved-from 객체가 valid but unspecified state(객체 자체는 유효하지만 기존 값은 알 수 없음)가 된다고 정의하지만, 이 보장이 모든 사용자 정의 타입·Unreal 타입에 자동으로 적용되는 것은 아니다. 재사용해야 한다면 `Data.Reset()`처럼 명시적으로 새 값을 설정한다.

```cpp
std::string Name = "Player";
std::string Moved = std::move(Name);
Name.clear(); // 표준 타입 기준으로는 valid한 연산

TArray<int32> Data = BuildData();
Consume(MoveTemp(Data));
// 이후 Data의 기존 요소에 의존하지 않는다. 재사용하려면:
Data.Reset();
```

## 헷갈리기 쉬운 부분

- `MoveTemp`를 "Move를 실행하는 함수"로 오해하는 것 — 실제로는 Value Category만 바꾸고, 이동 자체는 대상 타입의 Move Operation이 수행한다.
- `MoveTemp`를 썼으니 반드시 Resource Steal(복사 0회)이 일어난다고 단정하는 것 — 대상 타입이 Move Operation을 제공하지 않으면 다른 Overload가 선택될 수 있다.
- Moved-from 객체를 "사용하면 안 되는 invalid 객체"로 취급하는 것 — 표준 타입 기준으로는 유효하지만 값이 unspecified한 상태에 가깝다. 다만 이 규칙을 모든 타입에 일반화하면 안 된다.
- Performance를 이유로 습관적으로 모든 Value Parameter에 `MoveTemp`를 붙이는 것.

## 정리

Move Semantics는 "복사하지 않는 문법"이 아니라 lvalue를 xvalue로 취급해 Move Constructor/Assignment가 선택되게 만드는 Value Category/Overload 구조이며, 실제 이동은 대상 타입의 Move Operation이 수행한다는 것이 핵심이다.

## 관련 문서

- [함수의 데이터 전달 방식](../2026-07-13/함수의%20데이터%20전달%20방식.md)

## 참고 자료

- [Epic Games - MoveTemp](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Core/Templates/MoveTemp)
