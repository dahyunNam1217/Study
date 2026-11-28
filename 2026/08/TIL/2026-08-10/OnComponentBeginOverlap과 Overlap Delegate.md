# OnComponentBeginOverlap과 Overlap Delegate

> Collision Enabled, Object Type/Response, GenerateOverlapEvents 등 Collision 자체의 개념은 `Unreal Collision System`에서 다룬다. 이 문서는 그 설정이 끝난 Component에 실제로 **Overlap Delegate를 Binding하고 Callback을 처리하는 흐름**에 집중한다.

## 궁금했던 점

`OverlapBox->OnComponentBeginOverlap.AddDynamic(...)`을 Pointer 선언 직후에 바로 쓰는 예시를 그대로 따라 하면 실패한다. Component가 실제로 생성되지 않은 상태이기 때문이다. Collision Component 생성 → 설정 → Delegate Binding까지 하나의 흐름으로 이어져야 한다.

## 개념과 동작 방식

```text
UPROPERTY 선언
    ↓
CreateDefaultSubobject로 Collision Component 생성
    ↓
Root/Attachment 구성
    ↓
Collision 설정 (Unreal Collision System 참고)
    ↓
OnComponentBeginOverlap Delegate Binding (AddDynamic)
    ↓
UFUNCTION Callback에서 실제 Overlap 처리
```

`OnComponentBeginOverlap`은 `UPrimitiveComponent`가 제공하는 `BlueprintAssignable` Dynamic Multicast Delegate다. Epic 공식 문서에 따르면 이 Delegate는 Component가 다른 Component와 Overlap을 시작할 때 호출되며, **양쪽 Component 모두 `GenerateOverlapEvents`가 true여야** Event가 생성된다. Dynamic Multicast Delegate이므로 `AddDynamic`으로 등록하고, Callback에는 `UFUNCTION()`이 필요하다.

## 코드 예시

### Header

```cpp
class UBoxComponent;

UCLASS()
class AMyTriggerActor : public AActor
{
    GENERATED_BODY()

public:
    AMyTriggerActor();

protected:
    UFUNCTION()
    void HandleBeginOverlap(
        UPrimitiveComponent* OverlappedComponent,
        AActor* OtherActor,
        UPrimitiveComponent* OtherComp,
        int32 OtherBodyIndex,
        bool bFromSweep,
        const FHitResult& SweepResult
    );

private:
    UPROPERTY(VisibleAnywhere)
    TObjectPtr<UBoxComponent> OverlapBox;
};
```

### 생성부터 Binding까지

```cpp
AMyTriggerActor::AMyTriggerActor()
{
    PrimaryActorTick.bCanEverTick = false;

    // 1. Component 생성
    OverlapBox = CreateDefaultSubobject<UBoxComponent>(TEXT("OverlapBox"));
    SetRootComponent(OverlapBox);

    // 2. Collision 설정 (세부 개념은 Unreal Collision System 참고)
    OverlapBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    OverlapBox->SetCollisionObjectType(ECC_WorldDynamic);
    OverlapBox->SetCollisionResponseToAllChannels(ECR_Ignore);
    OverlapBox->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    OverlapBox->SetGenerateOverlapEvents(true);

    // 3. Delegate Binding
    OverlapBox->OnComponentBeginOverlap.AddDynamic(
        this, &AMyTriggerActor::HandleBeginOverlap
    );
}
```

### Delegate Signature와 Callback 처리

```cpp
void AMyTriggerActor::HandleBeginOverlap(
    UPrimitiveComponent* OverlappedComponent,
    AActor* OtherActor,
    UPrimitiveComponent* OtherComp,
    int32 OtherBodyIndex,
    bool bFromSweep,
    const FHitResult& SweepResult)
{
    if (!IsValid(OtherActor))
    {
        return;
    }

    if (!OtherActor->GetClass()->ImplementsInterface(UInteractable::StaticClass()))
    {
        return;
    }

    IInteractable::Execute_Interact(OtherActor, this);
}
```

주요 Parameter: `OverlappedComponent`(내 쪽 Event 발생 Component), `OtherActor`(상대 Actor), `OtherComp`(상대 Collision Component), `bFromSweep`/`SweepResult`(Sweep 이동 중 발생한 Overlap인지와 그 Hit 정보).

## 언제 사용하는가

### Delegate Signature를 정확히 맞춰야 하는 이유
Callback Signature가 Delegate와 하나라도 다르면(매개변수 타입/개수) `AddDynamic` Binding에서 Compile Error가 발생한다. `UFUNCTION과 함수 Reflection`에서 다룬 것과 같은 원리로, Reflection 기반 Binding은 Signature 일치가 전제 조건이다.

### Callback 안에서 Collision 판정과 Gameplay 판정을 분리하는 경우
Collision은 "공간적으로 Overlap했다"는 사실만 알려준다. "Player인가", "Interface를 구현했는가", "이미 처리된 대상인가", "Server Authority인가" 같은 Gameplay 조건은 Callback 안에서 별도로 판단해야 한다. Collision Filtering과 Gameplay Rule을 같은 층위로 섞지 않는다.

### Overlap이 발생하지 않을 때 확인하는 순서
Callback 코드부터 의심하기 전에 Collision Pipeline을 앞에서부터 확인한다.

```text
1. OverlapBox가 실제 생성됐는가?
2. Collision Enabled가 Query에 참여하는가?
3. 상대 Object Type에 대한 Response가 Overlap 가능한가?
4. 상대 Component의 Response는 무엇인가?
5. 양쪽 GenerateOverlapEvents가 true인가?
6. AddDynamic Binding이 실제 수행됐는가?
7. Callback Signature가 정확한가?
```

## 헷갈리기 쉬운 부분

- Component를 `CreateDefaultSubobject`로 생성하기 전에 Delegate를 Binding하려는 것 — Pointer가 아직 유효한 객체를 가리키지 않는다.
- 내 Component만 `SetGenerateOverlapEvents(true)`로 설정하고 상대 Component도 같은 조건인지 확인하지 않는 것.
- Callback 안에 Collision 판정과 Gameplay 판정(Player 여부, 중복 처리 방지 등)을 구분 없이 섞는 것.
- Overlap이 안 될 때 Callback 로직부터 고치려 드는 것 — Collision Pipeline 앞 단계(Enabled, Object Type/Response, GenerateOverlapEvents)를 먼저 확인해야 한다.

## 프로젝트 메모

상대 Pawn의 `GenerateOverlapEvents`를 껐을 때 Event 발생 여부, Response를 `Overlap → Ignore`로 바꿨을 때의 결과, `QueryOnly → NoCollision` 변경 시 Overlap Query 차이는 아직 직접 비교하지 않았다.

## 정리

`OnComponentBeginOverlap`을 쓰려면 Component 생성 → Collision 설정 → `AddDynamic` Binding까지 순서대로 갖춰야 하며, Callback Signature는 Delegate와 정확히 일치해야 한다. Callback 안에서는 Collision이 알려주는 "공간적 Overlap 사실"과 그 이후의 Gameplay 판정(Interface, 중복 처리, Authority 등)을 분리해서 처리한다.

## 관련 문서

- [Unreal Collision System](Unreal%20Collision%20System.md)
- [UFUNCTION과 함수 Reflection](../../../07/TIL/2026-07-28/UFUNCTION%EA%B3%BC%20%ED%95%A8%EC%88%98%20Reflection.md)
- [AddDynamic과 Dynamic Delegate](../2026-08-03/AddDynamic과%20Dynamic%20Delegate.md)

## 참고 자료

- https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Components/UPrimitiveComponent/OnComponentBeginOverlap
