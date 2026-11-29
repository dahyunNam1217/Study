# Lambda와 Capture

## 궁금했던 점

Timer, Delegate, Async Callback처럼 Lambda 생성 시점과 실행 시점이 다른 경우 Capture 방식에 따라 Dangling 문제가 생길 수 있어서, Value/Reference/`[this]` Capture의 차이를 정리했다.

## 개념과 동작 방식

Lambda는 `[capture](parameters) { body }` 형태의 이름 없는 Function Object다.

```cpp
int Count = 10;
auto Print = [Count]() { std::cout << Count; }; // Value Capture: Closure에 값 복사
Count = 20;
Print(); // 여전히 10 출력 — 원본과 분리됨
```

Reference Capture(`[&Count]`)는 기존 객체를 그대로 참조하므로, Lambda가 원본보다 오래 살아남으면 Dangling으로 이어진다.

```cpp
std::function<void()> MakeCallback()
{
    int LocalValue = 10;
    return [&LocalValue]() { std::cout << LocalValue; }; // 함수 종료 후 LocalValue Lifetime 끝남
}
```

가장 헷갈리기 쉬운 것은 `[this]`다. `[this]`는 **현재 객체 전체를 복사하는 것이 아니라 `this` Pointer 값만 Capture**한다. 그 Pointer가 가리키는 Object가 나중에 여전히 유효한지는 별개의 문제다. C++17부터의 `[*this]`는 반대로 현재 객체를 값으로 복사 Capture한다.

## 코드 예시

```cpp
// [this]: this Pointer 값만 Capture, Object Lifetime은 연장 안 됨
auto Callback = [this]() { HP -= 10; };

// [*this]: 현재 객체를 복사 Capture (C++17)
auto Callback2 = [*this]() { /* 복사된 상태 사용 */ };

// 게임 스레드에서 실행되는 UObject 콜백 예시
TWeakObjectPtr<AMyActor> WeakThis(this);
SomeCallback = [WeakThis]()
{
    if (AMyActor* Actor = WeakThis.Get())
    {
        Actor->UpdateState();
    }
};
```

## 언제 사용하는가

### Value Capture를 쓰는 경우
Lambda가 나중에 실행되고, 캡처 시점의 값을 그대로 보존해야 할 때.

### Reference Capture를 쓰는 경우
Lambda가 원본과 같은 Scope 안에서 즉시(또는 원본이 확실히 살아있는 동안만) 실행될 때.

### [this] 대신 TWeakObjectPtr를 쓰는 경우
Unreal Timer/Delegate/Async Callback처럼 Lambda 실행 시점에 Actor가 이미 Destroy되었을 수 있는 상황. `[this]`의 Pointer 값은 남아있어도 실제 UObject가 유효하다는 보장이 없으므로, `WeakThis.Get()`으로 실행 시점에 유효성을 확인한다.

이 예시는 게임 스레드용이다. 워커 작업에서는 결과 데이터만 넘기고, 게임 스레드에서 객체의 유효성을 확인한 뒤 Actor를 갱신한다. Weak/Soft 참조 자체는 객체 수명을 연장하지 않는다.

### [*this]를 쓰는 경우
현재 객체 상태의 스냅샷이 필요하고, 그 타입이 복사 가능할 때. Unreal UObject를 이 방식으로 복사하려는 접근과는 구분해야 한다 — UObject Lifetime 문제는 Pointer 정책(Weak/Soft)으로 풀어야 한다.

## 헷갈리기 쉬운 부분

- `[=]`를 "객체 전체까지 전부 복사"로 오해하는 것 — `[=]`은 사용된 Local Variable을 Copy Capture하는 것이고, 현재 객체의 Member 접근(`this`)에는 별도 규칙이 적용된다.
- `[this]`가 Object Lifetime을 연장해준다고 착각하는 것 — Pointer 값만 저장될 뿐이다.
- Timer/Delegate Callback에 `[this]`를 그대로 써서, Actor가 이미 Destroy된 뒤 Callback이 실행되는 경우를 방치하는 것.
- Callback 문제를 전부 Weak Capture로만 해결하려는 것 — Callback 자체를 취소/해제해야 하는지, 작업 완료까지 Object가 살아있어야 하는지에 따라 Delegate Handle 해제 같은 다른 Lifetime 정책이 더 맞을 수 있다.

## 정리

Lambda Capture 판단에서 가장 중요한 질문은 "지금 존재하는가"가 아니라 "Lambda가 실행될 때도 존재하는가"이며, `[this]`는 객체 복사가 아니라 Pointer Capture라는 것과, Unreal Callback에서는 상황에 따라 `TWeakObjectPtr` 같은 별도 Lifetime 정책이 필요하다는 것이 핵심이다.

## 관련 문서

- [Pointer와 Reference](../2026-07-13/Pointer와%20Reference.md)

## 참고 자료

- https://en.cppreference.com/w/cpp/language/lambda
