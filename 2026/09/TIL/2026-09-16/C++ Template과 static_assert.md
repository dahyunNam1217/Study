# C++ Template과 static_assert

## 개념과 원리

Template은 타입을 매개변수로 받아 같은 구현을 여러 타입에 재사용하는 C++ 기능이다. `static_assert`는 컴파일 시점에 조건을 검사해 잘못된 타입 사용을 막을 수 있다.
언리얼 컨테이너의 `TArray<T>`, `TSubclassOf<T>`도 타입 매개변수를 사용하는 예다.

## 컴파일 시점의 제약

Template 코드는 사용할 타입이 정해질 때 인스턴스화된다. `static_assert`는 컴파일 시점에 참·거짓을 계산할 수 있는 조건을 검사한다.

예제의 `std::is_arithmetic_v<T>`는 산술 타입인지 확인하는 표준 라이브러리 타입 특성으로, 사용하려면 `<type_traits>`가 필요하다. Unreal에서도 `TIs...` 계열의 타입 특성을 찾을 수 있으므로 코드베이스에 맞춰 사용한다.

## 언제 사용하는가

- 공통 계산이나 헬퍼 함수를 여러 타입에 적용할 때.
- 특정 기반 타입만 허용하는 API를 작성할 때.
- 런타임 오류보다 컴파일 단계에서 잘못된 사용을 찾고 싶을 때.

## 간단한 예시

```cpp
#include <type_traits>

template <typename T>
T ClampToNonNegative(T Value)
{
    static_assert(std::is_arithmetic_v<T> && !std::is_same_v<T, bool>, "숫자 타입만 사용 가능");
    return Value < T{} ? T{} : Value;
}
```

## 관련 개념

[TSubclassOf와 TSoftClassPtr](../2026-09-18/TSubclassOf%EC%99%80%20TSoftClassPtr.md)처럼 템플릿 인자를 이용한 타입 제한이 실제 Unreal API에 적용돼 있다.

## 정리하면서 확인할 점

런타임에만 알 수 있는 상태까지 `static_assert`로 검사할 수는 없다. 컴파일 타임에 결정 가능한 조건에서만 사용한다.
