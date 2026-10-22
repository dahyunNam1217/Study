# Interface 기반 Actor 탐색

> Interface 자체의 개념과 설계 판단은 `Unreal Interface: 필요성부터 실전 설계까지`에서 다뤘다. 이 문서는 그중 **Actor를 어떻게 찾을 것인가**, 특히 `GetAllActorsWithInterface`의 실제 비용과 대안에 집중한다.

## 궁금했던 점

`GetAllActorsOfClass`를 `GetAllActorsWithInterface`로 바꾸면 Cast 분기 문제(새 Class 추가 시 호출자 수정)는 해결되지만, "이제 검색 자체도 빨라졌다"고 착각하기 쉽다. 실제로는 Interface를 쓴다고 해서 World 전체 검색 비용이 자동으로 없어지는 것은 아니다.

## 개념과 동작 방식

`GetAllActorsOfClass`와 `GetAllActorsWithInterface`는 판별 기준만 다를 뿐, 둘 다 World의 Actor를 순회하는 Global Search다.

```cpp
// Class 기준
UGameplayStatics::GetAllActorsOfClass(GetWorld(), AMyDoor::StaticClass(), Actors);

// Interface(Capability) 기준
UGameplayStatics::GetAllActorsWithInterface(GetWorld(), UInteractable::StaticClass(), Actors);
```

| 구분 | GetAllActorsOfClass | GetAllActorsWithInterface |
|---|---|---|
| 판별 기준 | 구체 Class 상속 관계 | Interface 구현 여부 |
| 새 타입 추가 시 | 호출자가 Class를 알아야 확장 가능 | 호출자 수정 없이 확장 가능 |
| 검색 비용 | World 전체 순회 | World 전체 순회 (동일) |

Epic 공식 문서는 `GetAllActorsWithInterface`를 **very slow operation**으로 명시하며, World의 모든 Actor를 검색한다고 설명한다. 즉 Interface를 선택한 이유(서로 다른 Class 계층의 Door/Pickup/Lever를 호출자가 몰라도 되게 만드는 것)와, 그 Actor들을 "어떻게 찾을 것인가"는 별개의 문제다.

```text
1. 어떤 타입과 결합할 것인가?  → Interface (Capability 기준 호출)
2. 그 객체를 어떻게 발견할 것인가? → Overlap / Trace / Registry / Search
```

## 코드 예시

Global Search가 합리적인 경우는 **드물게 한 번 조회**할 때다.

```cpp
TArray<AActor*> SavableActors;
UGameplayStatics::GetAllActorsWithInterface(GetWorld(), UMySavableState::StaticClass(), SavableActors);

for (AActor* Actor : SavableActors)
{
    if (!IsValid(Actor)) continue;
    const FString ID = IMySavableState::Execute_GetID(Actor);
    // Save State 처리
}
```

Load 시 한 번, Round 종료 시 한 번처럼 호출 빈도가 낮다면 이 정도로 충분하다.

## 언제 사용하는가

### GetAllActorsWithInterface를 그대로 쓰는 경우
Save/Load 시 현재 모든 `ISavable` Actor 수집, Editor/Test Utility, Round 종료 시 일괄 처리, Level 초기화 시 목록을 한 번만 구성하는 경우처럼 **호출 빈도가 낮은 일회성 조회**.

### Registry로 바꾸는 경우
Match 내내 같은 Interface Actor 목록이 반복적으로 필요하다면, 매번 `GetAllActorsWithInterface`를 호출하는 대신 등록형 구조를 쓴다.

```text
Savable Actor BeginPlay  → SaveRegistry.Register(this)
Savable Actor EndPlay    → SaveRegistry.Unregister(this)
```

Registry는 `TWeakObjectPtr<AActor>` 등으로 관리할 수 있으며, Interface 타입 자체와 강하게 결합하지 않아도 된다. "검색은 필요할 때 World 전체를 조회"하는 것이고 "Registry는 변화가 발생할 때만 목록을 갱신"하는 것이므로, 데이터 변화 빈도보다 조회 빈도가 훨씬 높다면 Registry가 더 효율적이다.

### Trace/Overlap 뒤에 Interface만 확인하는 경우
Player가 눈앞의 Door와 상호작용해야 한다면 "모든 Interactable Actor를 검색해서 가장 가까운 것을 계산"하기보다, 이미 발견된 대상(Line Trace의 Hit Actor, Overlap의 OtherActor)에 대해 Interface 여부만 확인하는 편이 자연스럽다.

```text
Discovery (Trace / Overlap / Known Reference)
        ↓
Capability Check (Interface)
        ↓
Dispatch (Execute_)
```

이 구조는 "Interface로 무엇을 할지"와 "그 Actor를 어떻게 찾을지"를 분리해서 본다는 것을 보여준다.

## 선택 기준 요약

| 상황 | 권장 접근 |
|---|---|
| 특정 Concrete Class의 전용 기능이 필요 | `Cast<T>` |
| 이미 발견한 Actor의 Capability 확인 | Interface |
| World의 Interface 구현 Actor를 드물게 일괄 조회 | `GetAllActorsWithInterface` |
| 같은 Interface Actor 목록을 계속 사용 | Registry / Cache |
| 눈앞/범위 내 상호작용 대상 찾기 | Trace / Overlap → Interface |
| Actor 생성·제거 변화에 반응 | Register/Unregister Event |

## 헷갈리기 쉬운 부분

- Cast 분기 문제를 Interface로 해결했으니 검색 성능 문제도 함께 해결됐다고 착각하는 것 — 판별 기준만 바뀌었을 뿐 여전히 Global Search다.
- 매 Tick 또는 자주 발생하는 로직에서 `GetAllActorsWithInterface`를 반복 호출하는 것 — Registry로 바꿔야 할 신호다.
- 눈앞의 상호작용 대상 하나를 찾기 위해 World 전체를 Interface로 검색하는 것 — Trace/Overlap으로 이미 대상을 알고 있다면 그걸 활용해야 한다.

## 프로젝트 메모

현재 프로젝트의 `GetAllActorsWithInterface` 호출이 일회성인지 반복 호출인지, Interaction을 Trace 기반으로 바꿨을 때의 비교, Save 대상 Actor를 Registry로 관리했을 때의 장단점은 아직 직접 확인하지 않았다.

## 정리

`GetAllActorsWithInterface`는 Interface를 사용하지만 여전히 World 전체를 순회하는 매우 느린 Global Query이며, Interface가 해결하는 문제(결합도, 확장성)와 Actor를 찾는 방법(Search/Registry/Trace)은 서로 다른 설계 축이다. 조회가 드물면 Global Search로 충분하고, 반복적으로 필요하면 Registry를, 이미 대상을 알고 있다면 Trace/Overlap 뒤에 Interface만 확인하는 구조를 선택한다.

## 관련 문서

- [Unreal Interface: 필요성부터 실전 설계까지](../2026-08-07/Unreal_Interface_필요성부터_실전_설계까지.md)
- [Cast<>를 통한 Actor 타입 검사](../2026-08-12/Cast를%20통한%20Actor%20타입%20검사.md)

## 참고 자료

- https://dev.epicgames.com/documentation/en-us/unreal-engine/BlueprintAPI/Actor/GetAllActorswithInterface
