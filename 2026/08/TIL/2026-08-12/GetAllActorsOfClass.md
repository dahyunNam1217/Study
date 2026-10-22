# GetAllActorsOfClass

## 공부하게 된 이유

"필요한 Actor가 있으면 그때마다 `GetAllActorsOfClass`로 찾으면 된다"고 생각했다가, 이 함수가 World 전체를 순회하는 Global Query라서 호출 빈도에 따라 비용이 크게 달라진다는 것을 확인했다.

## 개념과 원리

```cpp
TArray<AActor*> FoundActors;
UGameplayStatics::GetAllActorsOfClass(GetWorld(), AMyCharacter::StaticClass(), FoundActors);
```

지정한 World에서 특정 Class(또는 그 파생 Class)에 해당하는 Actor를 전부 찾아 Output Array에 채운다. Epic 공식 문서도 Actor가 많으면 느릴 수 있다고 명시한다. 핵심은 "Actor를 찾는다"가 아니라 World 전체를 매번 순회하는 비용이 있다는 것이다.

## 코드 예시

### 일회성 검색 (적합)

```cpp
void AMyGameMode::BeginPlay()
{
    Super::BeginPlay();
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), ASpawnPoint::StaticClass(), CachedSpawnPoints);
}
```

Level 시작 이후 거의 변하지 않는 대상을 한 번 찾아 캐싱해두면 충분하다.

### 반복 검색 (문제)

```cpp
void AMyActor::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
    TArray<AActor*> Enemies;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), AEnemy::StaticClass(), Enemies);
}
```

60 FPS라면 1초에 약 60번, 10초에 약 600번 World를 다시 검색한다. 문제는 "O(N)이라 느리다"만이 아니라, 같은 대상을 매 Frame 다시 찾고 다시 배열에 담는 구조 자체가 불필요하다는 것이다.

## 언제 사용하는가

### 그대로 써도 되는 경우
Level 시작 시 Spawn Point 수집, Round 시작/종료 시 일괄 조회, Debug/Test 용도처럼 **호출 빈도가 낮은 일회성 조회**.

### 캐싱으로 바꾸는 경우
한 번 찾은 뒤 계속 필요하다면 Member에 보관한다.

```cpp
UPROPERTY()
TArray<TObjectPtr<ASpawnPoint>> CachedSpawnPoints;
```

단, Actor가 Runtime에 Destroy될 수 있다면 Strong Reference가 맞는지, Weak Reference가 더 적절한지(`Pointer와 Reference` 참고)를 함께 판단해야 한다.

### Registry로 바꾸는 경우
Actor 생성 시점을 알고 있다면 등록형 구조가 낫다.

```text
Enemy Spawn   → EnemyRegistry.Register(this)
Enemy EndPlay → EnemyRegistry.Unregister(this)
```

Global Search 없이 등록된 대상만 관리하며, 추가/삭제 시점이 명확해진다. 대신 Register/Unregister Lifecycle을 직접 관리해야 하고, 잘못 관리하면 stale reference가 남을 수 있다.

### Event 기반으로 바꾸는 경우
"매 Frame 상태가 바뀌었는지 반복 확인(Polling)"하는 대신 "바뀐 순간 알려주는" 구조(`OnPickupRegistered` 등)로 바꿀 수 있는지 먼저 검토한다.

### Interface 검색과의 차이
| 질문 | 적합한 접근 |
|---|---|
| 특정 Actor가 특정 Class인가? | `Cast<T>` |
| 특정 Actor가 특정 Capability를 지원하는가? | Interface 확인 |
| 지금 World의 특정 Class Actor를 한 번 조회 | `GetAllActorsOfClass` |
| 지금 World의 특정 Interface 구현 Actor를 한 번 조회 | `GetAllActorsWithInterface` |
| 같은 목록을 계속 사용해야 하는가? | Cache / Registry |

`GetAllActorsOfClass`와 `GetAllActorsWithInterface`는 판별 기준(Class vs Capability)만 다를 뿐, 둘 다 동일하게 World 전체를 순회하는 비용을 가진다.

## 주의할 점

- Tick이나 자주 실행되는 로직에서 습관적으로 `GetAllActorsOfClass`를 호출하는 것.
- 이미 참조를 가지고 있는 Actor에 대해 다시 Global Search를 하는 것.
- "Global Search를 쓰면 안 된다"고 일반화하는 것 — 호출 빈도와 데이터 변화 빈도를 기준으로 판단해야 한다.

## 정리

`GetAllActorsOfClass`는 World 전체를 순회하는 Global Query이며, 초기화나 드문 이벤트처럼 호출 빈도가 낮을 때는 적합하지만 반복 호출이 필요하다면 Cache, Registry, Event 구조로 바꾸는 것을 먼저 검토해야 한다. 선택 기준은 API 이름이 아니라 검색 범위 × 호출 빈도 × 데이터 변화 빈도다.

## 관련 문서

- [Interface 기반 Actor 탐색](../2026-08-05/Interface%20기반%20Actor%20탐색.md)
- [Pointer와 Reference](../../../07/TIL/2026-07-13/Pointer와%20Reference.md)

## 참고 자료

- [Epic Games - GetAllActorsOfClass](https://dev.epicgames.com/documentation/en-us/unreal-engine/BlueprintAPI/Actor/GetAllActorsOfClass)
