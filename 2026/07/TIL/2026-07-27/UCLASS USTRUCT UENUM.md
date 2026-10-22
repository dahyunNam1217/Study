# UCLASS / USTRUCT / UENUM

## 공부하게 된 이유

`UCLASS()`만 붙이면 자동으로 Blueprint Parent가 되고 변수 타입으로도 쓸 수 있다고 착각했다가, Reflection 등록(UCLASS/USTRUCT/UENUM)과 Blueprint 노출(Blueprintable/BlueprintType)이 서로 다른 단계라는 것을 확인했다.

## 개념과 원리

세 매크로는 각각 Class/Struct/Enum을 Unreal Reflection System에 등록하는 역할을 하며, 등록 자체와 Blueprint 노출 여부는 별개의 Specifier가 결정한다.

```text
UCLASS  → UObject 계열 Class를 등록
USTRUCT → UObject가 아닌 Struct를 등록 (GC 대상 아님, 값 타입으로 사용)
UENUM   → Enum을 등록
```

`UCLASS()`만 붙었다고 Blueprint Parent가 되는 것이 아니라 `Blueprintable`이 그 여부를 결정하며, 기본값은 `NotBlueprintable`이다(단, Parent가 이미 `Blueprintable`이면 그 정책을 상속받을 수 있다). `BlueprintType`은 완전히 다른 질문 — "이 Type을 Blueprint 변수/Pin Type으로 쓸 수 있는가" — 에 답한다.

```text
Blueprintable  → 이 Class를 Parent로 Blueprint를 만들 수 있는가?
BlueprintType  → 이 Type을 Blueprint 변수 Type으로 쓸 수 있는가?
```

`USTRUCT`로 등록된 struct는 `UObject`가 아니므로 `NewObject`나 GC Object Identity를 갖지 않으며 보통 값 타입(함수 Parameter, Save Record, Data Table Row, Replicated Property의 Struct Value)으로 쓴다. 다만 Struct 자체가 GC 대상이 아니라는 것과, 그 Struct 안의 `UPROPERTY() UObject Reference`가 GC Tracking에 참여할 수 없다는 것은 다른 이야기다 — 내부 UObject Reference는 여전히 추적될 수 있다.

`UCLASS(Abstract)`는 Unreal Class를 직접 Instance화/배치하지 못하게 막는 Class Policy이며, C++의 Pure Virtual(`= 0`)과는 다른 층위의 개념이다. 둘을 함께 쓸 수는 있지만 역할이 다르다.

## 코드 예시

```cpp
UCLASS(Blueprintable, BlueprintType)
class UMyDataObject : public UObject { GENERATED_BODY() };

USTRUCT(BlueprintType)
struct FPlayerData
{
    GENERATED_BODY()
    UPROPERTY(EditAnywhere) int32 Level = 1;
    UPROPERTY(EditAnywhere) float Health = 100.0f;
};

UENUM(BlueprintType)
enum class EMatchPhase : uint8 { Lobby, Countdown, Playing, Finished };

UCLASS(Abstract, Blueprintable)
class AWeaponBase : public AActor { GENERATED_BODY() };
```

## 세 매크로 비교

| 구분 | 대상 | Reflection 등록 | Blueprint Parent 허용 | Blueprint 변수 Type 허용 |
|---|---|---|---|---|
| `UCLASS` | UObject 계열 Class | O | `Blueprintable` | `BlueprintType` |
| `USTRUCT` | 일반 Struct (Non-UObject) | O | 해당 없음 | `BlueprintType` |
| `UENUM` | Enum | O | 해당 없음 | `BlueprintType` |

## 언제 사용하는가

### UCLASS()만 쓰는 경우
Module 내부에서만 쓰는 UObject 계열 타입이거나, Parent가 이미 필요한 Blueprint 정책을 제공하는 경우.

### Blueprintable을 추가하는 경우
디자이너가 이 Class를 Parent로 Blueprint를 만들어야 할 때.

### BlueprintType을 추가하는 경우
Class/Struct/Enum을 Blueprint 변수나 Pin의 Type으로 노출해야 할 때 — Parent/Child 관계와 무관하게 별도로 켜야 한다.

## 주의할 점

- `UCLASS()`만 보고 이 Class가 Blueprint Parent인지 아닌지 판단하는 것 — Parent에서 상속된 `Blueprintable` 정책까지 함께 확인해야 한다.
- `USTRUCT()`(BlueprintType 없음)로 선언한 struct를 Blueprint 변수 Pin에 노출하려는 것 — Reflection 등록과 Blueprint Type 노출은 별개다.
- `UCLASS(Abstract)`를 C++ Pure Virtual Class와 동일한 개념으로 설명하는 것.
- `enum class : uint8` 패턴을 "Reflection 등록은 반드시 uint8만 가능하다"는 일반 규칙으로 확장하는 것.

## 정리

UCLASS/USTRUCT/UENUM은 Reflection 등록을 담당하고, `Blueprintable`(Parent 허용)과 `BlueprintType`(변수 Type 허용)은 그와 별개의 Blueprint 노출 정책이다. "매크로 하나 붙이면 Blueprint에 전부 노출된다"는 가정을 피해야 한다.

## 관련 문서

- [Unreal Reflection System](Unreal%20Reflection%20System.md)
- [GENERATED_BODY와 .generated.h](GENERATED_BODY와%20.generated.h.md)

## 참고 자료

- [Epic Games - class specifiers](https://dev.epicgames.com/documentation/unreal-engine/class-specifiers)
