# Blueprint 실행 흐름 → C++ Control Flow

> C++/Blueprint 책임 분리, 전체 변환 사고방식(State Owner, Network Boundary 등)은 `Blueprint를 C++로 변환하는 사고방식`에서 다룬다. 이 문서는 그중 \*\*Blueprint Graph의 실행 흐름 자체를 C++ Control Flow로 어떻게 옮길 것인가\*\*에 집중한다.

## 궁금했던 점

"Branch는 if, ForEach는 for"처럼 Node를 문법으로 1:1 대응시켜 옮기면, Blueprint에서는 자연스러웠던 흐름이 C++에서는 중첩이 깊고 읽기 어려운 코드가 되는 경우가 많았다. Node 대응표를 외우기 전에, Graph의 실행 의도를 먼저 문장으로 복원하는 과정이 필요했다.

> 현재 문서에는 원본 Blueprint Graph 캡처나 실제 실행 로그가 없으므로, 아래 내용은 기존에 기록된 예시 흐름을 기준으로 구조를 정리한 것이다. 실제 프로젝트에서의 동일 동작 여부는 별도 로그/테스트로 확인해야 한다.

## 어떻게 동작하는가: 실행 흐름을 문장으로 먼저 복원한다

Blueprint Graph를 바로 코드로 옮기기 전에 실행 핀을 문장으로 바꿔본다.

```text
1. Overlap이 발생한다.
2. 상대 Actor가 유효하지 않으면 아무것도 하지 않는다.
3. 필요한 Component들을 순회한다.
4. HealthComponent인 경우만 처리한다.
5. 상태를 변경하고 Damage 함수를 호출한다.
```

이렇게 정리하면 Node 배치 때문에 복잡해 보이던 로직도 "처리할 수 없는 조건을 먼저 제거하고, 처리 가능한 대상에만 실제 로직을 수행한다"는 단순한 구조로 보인다. C++에서는 이 의도를 가장 읽기 쉬운 Control Flow로 표현하면 된다.

## 코드에서 바뀌는 부분

### Branch → if / Guard Clause

Blueprint에서 Branch가 중첩되어 있으면 그대로 옮길 경우 중첩이 깊어진다.

```cpp
// 그대로 옮긴 경우
if (IsValid(OtherActor))
{
    if (OtherActor != this)
    {
        if (CanProcess(OtherActor))
        {
            // 실제 처리
        }
    }
}

// Guard Clause로 재구성
if (!IsValid(OtherActor)) return;
if (OtherActor == this) return;
if (!CanProcess(OtherActor)) return;
// 실제 처리
```

판단 기준은 "이 Branch가 실패 조건 검사인가, 서로 다른 두 결과 중 선택인가"이다. 실패 조건 검사라면 Guard Clause로 평탄화하고, 두 결과 모두 의미가 있는 분기(`bIsAlive` → `HandleAlive()`/`HandleDead()`)라면 `if/else`를 그대로 유지하는 것이 자연스럽다.

### ForEach → Loop

Blueprint의 `ForEachLoop`는 Array Element와 Index를 함께 제공하지만, C++에서는 실제로 Index가 필요한지부터 판단한다.

```cpp
// 요소만 필요
for (UActorComponent\* Component : Components) { /\* ... \*/ }

// Index도 의미가 있음
for (int32 Index = 0; Index < Components.Num(); ++Index)
{
    UActorComponent\* Component = Components\[Index];
}
```

"ForEachLoop → range-based for"로 고정하지 말고, Array Index가 실제 로직에 쓰이는지 여부로 선택한다.

### Cast To → 실패 경로 명시

Blueprint `Cast To`는 성공/실패 실행 경로가 시각적으로 구분되지만, C++의 `Cast<>`는 실패 시 `nullptr`을 반환할 뿐이므로 그 뒤 처리를 직접 작성해야 한다.

```cpp
UHealthComponent\* HealthComponent = Cast<UHealthComponent>(Component);
if (!HealthComponent)
{
    continue; // Loop 내부: 현재 요소만 건너뜀
}
```

Blueprint의 실패 Execution Pin이 "함수 전체 종료"였는지 "다음 Array Element로 진행"이었는지 확인한 뒤, `return`(함수 종료)과 `continue`(현재 요소만 건너뛰고 계속)를 구분해서 선택해야 한다.

### Set → 상태 변경 (소유권 재검토)

```cpp
HealthComponent->bIsDamaged = true; // Blueprint Set을 그대로 옮긴 형태
```

문법적으로는 옮길 수 있지만, C++로 옮기는 김에 "이 상태를 외부에서 직접 수정하게 둘 것인가"를 재검토할 수 있다.

```cpp
HealthComponent->ApplyDamage(Damage); // 상태 변경 책임을 Component 내부로 위임

void UHealthComponent::ApplyDamage(float Damage)
{
    CurrentHealth -= Damage;
    bIsDamaged = true;
}
```

이렇게 하면 외부 코드는 HealthComponent의 내부 상태 변경 규칙을 알 필요가 없어진다. Set Node를 `=`로 옮기는 것이 끝이 아니라, 상태 소유자가 누구인지 다시 확인하는 계기로 삼는다.

### Function Node → 호출 조건까지 포함

```cpp
if (!HealthComponent) continue;
HealthComponent->ApplyDamage(Damage);
```

Blueprint에서는 Object Pin 연결과 Cast 실패 흐름을 Graph가 시각적으로 보여주지만, C++에서는 "호출 대상이 반드시 존재해야 하는가(초기화 단계에서 확보 가능한가), 존재하지 않는 경우를 정상적으로 건너뛸 것인가"까지 코드에 직접 드러나야 한다.

## 전체 흐름을 C++로 다시 구성한 예시

```cpp
void AMyActor::HandleBeginOverlap(
    UPrimitiveComponent\* OverlappedComponent, AActor\* OtherActor,
    UPrimitiveComponent\* OtherComp, int32 OtherBodyIndex,
    bool bFromSweep, const FHitResult& SweepResult)
{
    if (!IsValid(OtherActor)) return;

    TArray<UActorComponent\*> Components;
    OtherActor->GetComponents(Components);

    for (UActorComponent\* Component : Components)
    {
        UHealthComponent\* HealthComponent = Cast<UHealthComponent>(Component);
        if (!HealthComponent) continue;

        HealthComponent->ApplyDamage(Damage);
    }
}
```

핵심은 "Node를 몇 줄의 C++로 바꿨다"가 아니라, 실패 조건을 Guard Clause로 분리하고, Loop 내부 실패는 `continue`로 표현하고, 상태 변경 책임을 Component API에 위임했다는 것이다. 이렇게 해야 단순 번역이 아니라 Control Flow와 책임을 다시 정리하는 Refactoring이 된다.

## 동일 동작 검증 체크리스트

C++로 컴파일됐다고 Blueprint와 동일하게 동작한다고 볼 수는 없다. 변환 뒤에는 최소한 다음을 비교해야 한다.

```text
\[ ] Overlap이 동일한 조건에서 발생하는가?
\[ ] OtherActor가 Invalid일 때 아무 동작도 하지 않는가?
\[ ] 대상 Component 탐색 범위가 기존 BP와 동일한가?
\[ ] Cast 실패 시 다음 Component로 정상 진행하는가?
\[ ] Damage 적용 횟수가 동일한가?
\[ ] 상태 변경의 주체가 달라지면서 Side Effect가 사라지지 않았는가?
```

Blueprint 실행 로그와 C++ 실행 로그를 비교해야 "변환했다"가 아니라 "동일 동작을 검증했다"는 기록이 된다. 현재 문서에는 해당 실행 로그가 없으므로 결과를 만들어 기록하지 않는다.

## Node 대응표 (분석 이후 참고용)

|Blueprint|C++ 후보|추가 판단|
|-|-|-|
|Branch|`if`, `if/else`, Guard Clause|실패 조건인지 결과 분기인지|
|ForEachLoop|range-based `for`, index `for`|Index가 필요한지|
|Cast To|`Cast<T>()`|실패 시 `return`/`continue`/별도 처리|
|Set|`=` 또는 상태 변경 함수|상태 소유권을 외부에 노출할지|
|Function Node|Function Call|대상 유효성/호출 책임|
|Event|Override / Callback / Function / RPC|누가 호출하는지|

이 표는 출발점이 아니라 위 분석 과정을 거친 뒤 선택지를 정리하는 표다.

## 정리

Blueprint Graph를 C++로 옮길 때는 먼저 실행 흐름을 문장으로 복원해 실제 의도를 파악하고, Branch는 실패 조건인지 결과 분기인지에 따라 Guard Clause와 `if/else`를 구분하며, Loop 내부의 실패 처리는 `return`과 `continue`를 구분한다. Set Node는 그대로 `=`로 옮기지 말고 상태 소유권을 재검토하고, 변환의 완료 기준은 컴파일 성공이 아니라 동일한 입력에서 동일한 Gameplay 결과가 나오는지 로그로 검증하는 것이다.

## 관련 문서

* Blueprint를 C++로 변환하는 사고방식
* IsValid / nullptr / Guard Clause
* OnComponentBeginOverlap과 Overlap Delegate

## 참고 자료

* https://dev.epicgames.com/documentation/unreal-engine/blueprint-visual-scripting-in-unreal-engine
