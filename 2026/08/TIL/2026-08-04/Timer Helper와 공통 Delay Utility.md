# Timer Helper와 공통 Delay Utility

## 연결되는 개념

`FTimerManager / FTimerHandle / FTimerDelegate`, `One-shot / Repeating Timer`에서 Timer를 등록하고 관리하는 기본 API를 다뤘다. Timer API를 반복해서 사용하는 경우 공통 함수로 묶을 필요가 있는지 살펴봤다.

## 문제 상황: 반복되는 보일러플레이트

여러 클래스에서 "몇 초 뒤에 한 번 실행"이라는 동일한 패턴을 반복해서 작성하게 되는 경우가 많다.

```cpp
// AWeapon에서
GetWorld()->GetTimerManager().SetTimer(ReloadTimerHandle, this, &AWeapon::OnReloadComplete, 2.0f, false);

// AMyCharacter에서
GetWorld()->GetTimerManager().SetTimer(RespawnTimerHandle, this, &AMyCharacter::OnRespawn, 3.0f, false);
```

매번 `GetWorld()->GetTimerManager()`를 호출하고, Handle을 선언하고, 시그니처를 맞추는 반복 작업이 여러 클래스에 흩어지게 된다.

## 공통 Utility 함수로 묶는 방향

이런 반복을 줄이기 위해, 별도의 정적(static) 헬퍼 함수나 함수 라이브러리로 감싸는 방식을 고려할 수 있다.

```cpp
// 개념적 예시 (실제 프로젝트 검증은 아직 하지 않음)
UCLASS()
class UDelayHelper : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()
public:
    static void DelayedCall(UObject* WorldContext, float Delay, TFunction<void()> Callback);
};
```

```cpp
UDelayHelper::DelayedCall(this, 2.0f, [this]() { OnReloadComplete(); });
```

이 호출은 수명 정책을 생략한 발췌다. 콜백이 실행될 때 객체가 살아 있다는 보장이 없다면, 게임 스레드 콜백에서 약한 참조의 유효성을 확인하거나 객체 수명이 끝날 때 예약을 취소해야 한다.

- `TFunction<void()>`을 매개변수로 받으면, `FTimerDelegate`에서 다룬 Lambda 기반 콜백을 감싸는 방식으로 호출부의 코드가 훨씬 간결해진다.
- 다만 이런 헬퍼 함수 내부에서 `FTimerHandle`을 어떻게 관리할 것인가(호출부에서 취소가 필요 없다고 가정하는지, 아니면 Handle을 반환해서 호출부가 관리하게 할지)는 설계 선택의 문제이며, 이 구조는 아직 구현·검증하지 않았다.

## 왜 이런 방향이 유효한가 (원칙 차원의 근거)

`Component 기반 책임 분리`에서 다룬 "재사용 가능성이 있는 로직은 분리한다"는 판단 기준이 여기에도 적용된다. 여러 클래스에서 반복적으로 나타나는 "일정 시간 뒤 콜백 실행"이라는 패턴은, 그 자체로 하나의 독립된 유틸리티로 뽑아낼 만한 재사용 가치가 있다.

```text
반복되는 패턴 발견
        │  (여러 클래스에서 SetTimer + Handle 선언 반복)
        ▼
공통 유틸리티로 추출 후보로 판단
        │  (Component 기반 책임 분리에서의 재사용성 판단 기준과 동일)
        ▼
검증 필요: 실제로 이 추출이 코드를 더 명확하게 만드는가, 아니면 오히려 간접 호출이 늘어나 추적이 어려워지는가
```

## 확인해볼 것들

- `TFunction`을 매개변수로 받는 헬퍼가 `FTimerHandle` 관리(특히 취소 필요성)를 충분히 커버할 수 있는지.
- `UBlueprintFunctionLibrary` 형태의 정적 함수로 만들 때, `WorldContext` 전달 방식이 실제로 다양한 호출 상황(Actor 내부, Component 내부 등)에서 문제없이 동작하는지.
- 이런 추상화가 실제 프로젝트 규모에서 유지보수를 더 쉽게 만드는지, 혹은 불필요한 간접 레벨을 추가하는지.

> 구현·적용까지 확인한 내용은 아니다. 현재는 설계 방향만 정리했다.

## 정리

- 여러 클래스에서 반복되는 "지연 콜백 실행" 패턴은 공통 유틸리티로 추출할 후보가 된다.
- 추출의 판단 기준은 `Component 기반 책임 분리`에서 다룬 재사용성 원칙과 동일하다.
- 다만 이 추출이 실제로 유용한지는 `FTimerHandle` 관리 방식과 실제 사용 편의성을 검증해봐야 확정할 수 있다.

## 관련 개념

- [FTimerManager / FTimerHandle / FTimerDelegate](Unreal%20Timer%20System.md)
- One-shot / Repeating Timer
- Component 기반 책임 분리 (재사용성 판단 기준)

## 추가로 확인할 내용

- 실제로 Timer Helper를 구현해서 여러 클래스에 적용해보고, 유용성과 한계를 재검증
- FTimerHandle 관리 방식(호출부 반환 vs 내부 처리)에 대한 설계 결정
