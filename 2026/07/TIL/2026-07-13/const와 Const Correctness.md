# const와 Const Correctness

## 공부하게 된 이유

`const&`를 매개변수로 쓰다가, `const`가 변수·참조·멤버 함수에서 각각 무엇을 막는지 헷갈려서 정리했다.

## 개념과 원리

- `const` 변수는 선언 이후 재대입을 컴파일 단계에서 차단한다.
- `const&`는 원본을 참조하되, 그 참조를 통해서는 값을 수정할 수 없게 만든다. 원본 자체가 항상 상수라는 뜻은 아니다.
- 멤버 함수 뒤에 `const`를 붙이면, 그 함수 안에서 `this`로 접근하는 일반 비정적 멤버를 수정할 수 없다. `mutable` 멤버는 예외다.
- `const` 객체(`const Player&` 등)에서는 `const`가 붙은 멤버 함수만 호출할 수 있다.
- Getter는 기본적으로 `const`로 선언해야, `const&`로 전달된 객체에서도 그 Getter를 호출할 수 있다.
- Const Correctness: "수정하지 않을 것이라면 코드에서 명시적으로 const로 표현한다"는 원칙.

## 코드 예시

```cpp
class Player
{
public:
    int GetHP() const { return HP; } // const 없으면 const Player&에서 호출 불가

private:
    int HP = 100;
};

void PrintHP(const Player& player)
{
    player.GetHP(); // OK
}
```

## 언제 사용하는가

- 값이 바뀌지 않아야 하면 `const` 변수, 원본 수정이 없다면 매개변수를 `const&`, 객체 상태를 바꾸지 않는 멤버 함수는 `const`.
- 구분: `const&`의 const는 "이 경로로는 수정 불가"이지 "원본이 상수"라는 뜻이 아니다.
- 주의: Getter에 `const`를 빠뜨려서 `const&`로 받은 객체에서 호출이 안 되는 경우.

## 정리

Const Correctness는 수정 여부를 타입 시스템으로 명시하는 것이며, 컴파일러가 실수를 미리 잡아주고 함수 시그니처만으로 의도를 드러낼 수 있게 한다.

## 참고 자료

- https://en.cppreference.com/w/cpp/language/cv
