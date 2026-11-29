# Unreal 클래스 네이밍과 타입 Prefix

## 공부하게 된 이유

`UCLASS()`가 붙은 클래스인데 `A`나 `U`로 시작하지 않으면 컴파일 에러가 난다는 것을 확인하면서, Prefix가 단순 표기 관례가 아니라는 것을 정리했다.

## 개념과 원리

| Prefix | 의미 | 예시 |
|---|---|---|
| `A` | `AActor` 상속 | `ACharacter`, `APlayerController` |
| `U` | `UObject` 상속 (Actor 제외) | `UActorComponent`, `UGameInstance` |
| `F` | 일반 Struct, UObject 아님 | `FVector`, `FString` |
| `E` | Enum | `EMovementMode` |
| `I` | Interface | `IInteractable` |
| `T` | Template | `TArray`, `TSubclassOf` |

- UHT(Unreal Header Tool)가 이 Prefix를 실제로 파싱 시점에 검사한다. `UCLASS()`가 붙은 클래스가 `A`/`U`로 시작하지 않으면 컴파일 에러가 발생한다 — 즉 권장 사항이 아니라 Reflection 매크로를 쓰는 순간 지켜야 하는 규칙이다.
- `A` vs `U` 구분 기준은 단 하나, "`AActor`를 상속받는가"이다. `USceneComponent`는 Transform을 가져도 `AActor`가 아니므로 `U`를 쓴다.

## 코드 예시

```cpp
UCLASS()
class MYGAME_API PlayerCharacter : public ACharacter // Prefix 없음 → 컴파일 에러
{
    GENERATED_BODY()
};

UCLASS()
class MYGAME_API APlayerCharacter : public ACharacter // OK
{
    GENERATED_BODY()
};
```

## 언제 사용하는가

- 새 `UCLASS`/`USTRUCT`/`UENUM`을 만들 때, `A`와 `U`의 구분에만 Actor 상속 여부를 쓴다. 값 타입·구조체는 `F`, 열거형은 `E`, 인터페이스 구현 타입은 `I`, 템플릿 타입에는 관례상 `T`를 쓴다.
- 구분: `DONTMELT_API` 같은 Module API Macro와 타입 Prefix(`A`/`U`/`F`)는 완전히 다른 것이다 — 전자는 모듈 경계를 넘는 Symbol 노출 여부, 후자는 클래스 계열 표시다. 둘이 선언부에 나란히 붙어 있어서(`class DONTMELT_API APlayerCharacter`) 혼동하기 쉽다.
- 주의: `UObject` 파생이라고 무조건 `U`를 붙이지 않고 `AActor` 여부를 먼저 확인하지 않는 것.

## 정리

Prefix는 UHT가 실제로 검사하는 규칙이며, `A`/`U`는 "AActor 상속 여부" 하나로 결정되고, `_API` 매크로와는 목적이 다른 별개의 표시다.

## 참고 자료

- https://dev.epicgames.com/documentation/en-us/unreal-engine/coding-standard
