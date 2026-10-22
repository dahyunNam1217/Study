# Cast와 런타임 타입 검사

## 개념과 원리

언리얼의 `Cast<T>()`는 `UObject` 기반 타입 사이의 런타임 타입 검사와 변환에 사용한다. 지정한 타입으로 취급할 수 없으면 `nullptr`을 반환한다.
`IsA()`는 해당 계열의 객체인지 확인하는 데 초점이 있고, `Cast`는 그 결과를 실제 타입 포인터로 받아 후속 기능을 호출할 때 편리하다.

## Cast 결과와 클래스 비교

`Cast<타입>(Object)`는 해당 타입으로 사용할 수 있는 객체인지 검사하고 적절하지 않으면 `nullptr`을 반환한다. 따라서 캐스팅 결과를 바로 역참조하지 않고 유효성을 확인해야 한다.

정확히 같은 클래스인지 확인하는 경우와 해당 클래스를 상속한 객체까지 허용하는 경우는 다르다. `GetClass() == ...`와 `IsA(...)`의 비교 목적을 구분한다.

## 언제 사용하는가

- Overlap 이벤트에서 전달받은 Actor가 특정 Character인지 확인할 때.
- `GetOwner()`, `GetController()` 결과를 원하는 하위 타입으로 다룰 때.
- 런타임에 부모 타입으로 전달되는 객체를 처리할 때.

## 간단한 예시

```cpp
if (AMyCharacter* Character = Cast<AMyCharacter>(OtherActor))
{
    Character->DoAction();
}
```

## 다른 학습 내용과 연결

[StaticClass GetClass IsA](StaticClass%20GetClass%20IsA.md)와 연결된다. `Cast`가 자주 반복된다면 객체 사이 의존성과 Interface 사용 가능성도 확인할 필요가 있다.

## 헷갈리기 쉬운 점

일반 C++ 타입을 변환할 때의 `static_cast`와 언리얼 `UObject` 계열에서 사용하는 `Cast`는 같은 용도가 아니다.
