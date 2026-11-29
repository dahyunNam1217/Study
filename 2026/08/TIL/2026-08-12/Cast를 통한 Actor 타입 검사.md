# Cast<>를 통한 Actor 타입 검사

## 연결되는 개념

`OnComponentBeginOverlap과 Overlap Delegate`에서 `OtherActor`가 `AActor*` 타입으로 전달된다는 것을 확인했다. 하지만 실제로는 그 `OtherActor`가 정확히 어떤 클래스(플레이어인지, 아이템인지, 몬스터인지)인지에 따라 다르게 반응해야 하는 경우가 많다. 여기서는 그것을 판별하는 `Cast<>`를 정리했다.

## 개념과 원리

`Cast<T>()`는 특정 객체가 실제로 `T`(또는 `T`의 파생 클래스) 타입인지 확인하고, 맞다면 그 타입의 포인터로 변환해서 반환하는 함수다. 아니라면 `nullptr`을 반환한다.

```cpp
void AMyActor::HandleBeginOverlap(..., AActor* OtherActor, ...)
{
    AMyCharacter* Character = Cast<AMyCharacter>(OtherActor);
    if (Character)
    {
        // OtherActor가 실제로 AMyCharacter(또는 그 파생 클래스)일 때만 이 블록 실행
    }
}
```

- `상속과 다형성`에서 다룬 대로 `AMyCharacter`는 `AActor`의 파생 클래스이므로, `AActor*` 타입 변수가 실제로는 `AMyCharacter` 인스턴스를 가리키고 있을 수 있다. `Cast`는 이 실제 타입을 런타임에 확인하는 방법이다.

## 왜 그냥 형변환(캐스팅)을 쓰지 않는가

C++ 표준의 `static_cast`나 C 스타일 캐스팅은 컴파일 타임에 "이 타입일 것"이라고 가정하고 강제로 변환할 뿐, 실제로 그 타입이 맞는지 검증하지 않는다.

```cpp
AMyCharacter* Character = static_cast<AMyCharacter*>(OtherActor); // 실제로 AMyCharacter가 아니어도 컴파일됨, 위험
```

만약 `OtherActor`가 실제로는 `AItemPickup`이었다면, 이 코드는 `AItemPickup` 객체를 `AMyCharacter`인 것처럼 잘못 취급하게 되어 정의되지 않은 동작으로 이어질 수 있다. `Unreal의 Cast<>`는 Reflection 정보(`Reflection System`에서 다룬 UClass 정보)를 이용해 **런타임에 실제 타입을 확인**하고, 일치하지 않으면 안전하게 `nullptr`을 반환한다.

## Cast 실패 시 nullptr 처리

```cpp
AMyCharacter* Character = Cast<AMyCharacter>(OtherActor);
if (Character)
{
    // 이 발췌는 AMyCharacter가 TakeDamage(float)를 별도로 정의한 경우다.
    Character->TakeDamage(10.0f);
}
// Character가 nullptr이면(다른 타입이었다면) 이 블록은 그냥 건너뛰어짐
```

위의 한 인자 호출은 `AMyCharacter`에 별도 `TakeDamage(float)` 오버로드가 있을 때의 발췌다. 기본 `AActor::TakeDamage`는 `float DamageAmount`, `const FDamageEvent& DamageEvent`, `AController* EventInstigator`, `AActor* DamageCauser`를 받는다.

- `Pointer와 Reference`에서 다룬 "값이 없을 수도 있는 상황"이 `Cast` 실패 시 그대로 나타난다. 이 nullptr 체크를 생략하면 `Character->TakeDamage()`가 nullptr 역참조로 이어져 크래시가 발생한다.

## 판단 기준: Cast를 쓸 때와 다른 방법을 쓸 때

- 상대가 특정 구체 클래스(또는 그 파생 클래스)일 때만 특별한 처리가 필요한가? → `Cast<T>()`
- 상대가 어떤 클래스든 상관없이 "특정 기능(Component)을 가지고 있는지"만 확인하면 되는가? → `FindComponentByClass를 통한 Component 탐색`에서 다룬 방식이 더 적합할 수 있다.
- 상대가 어떤 클래스든 상관없이 "특정 행동을 할 수 있는지"만 확인하면 되는가? → 이후 다룰 Interface 기반 접근이 더 적합할 수 있다.

`Cast<T>()`는 "구체적인 클래스가 무엇인지"를 직접 검사하는 방식이므로, `C++ 상속과 다형성`에서 다룬 다형성(타입을 몰라도 동작하게 만드는 것)의 이점을 일부 포기하는 접근이라는 점도 함께 고려할 필요가 있다. Cast를 많이 사용할수록 코드가 특정 구체 클래스들에 의존하게 되어 확장성이 떨어질 수 있다.

## 정리

- `Cast<T>()`는 런타임에 실제 타입을 확인해서, 맞으면 해당 타입 포인터를, 아니면 `nullptr`을 반환하는 안전한 타입 변환 방법이다.
- C++ 표준 캐스팅과 달리 Unreal의 Reflection 정보를 이용해 실제 타입을 검증하므로, 잘못된 타입으로 취급하는 위험을 방지한다.
- Cast 결과는 항상 nullptr일 수 있다는 것을 전제로 사용해야 하며, Cast에 지나치게 의존하면 다형성의 이점(구체 타입 무관하게 동작하는 것)을 상실할 수 있다.

## 관련 개념

- [OnComponentBeginOverlap과 Overlap Delegate](../2026-08-10/OnComponentBeginOverlap과%20Overlap%20Delegate.md)
- [C++ 상속과 다형성](../../../07/TIL/2026-07-17/C++%20%EC%83%81%EC%86%8D%EA%B3%BC%20%EB%8B%A4%ED%98%95%EC%84%B1.md)
- [Pointer와 Reference (nullptr)](../../../07/TIL/2026-07-13/Pointer%EC%99%80%20Reference.md)
- Reflection System (Cast가 활용하는 타입 정보)
- FindComponentByClass (기능 기반 탐색과의 대조)
