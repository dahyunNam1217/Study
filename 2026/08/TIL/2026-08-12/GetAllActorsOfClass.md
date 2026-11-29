# GetAllActorsOfClass

## 공부하게 된 이유

필요한 Actor를 그때마다 `GetAllActorsOfClass`로 찾는 패턴에서 호출 빈도에 따른 비용을 고려하게 됐다.

## 개념과 원리

```cpp
TArray<AActor*> FoundActors;
UGameplayStatics::GetAllActorsOfClass(GetWorld(), AMyCharacter::StaticClass(), FoundActors);
```

지정한 World에서 특정 Class 또는 파생 Class의 Actor를 찾아 Output Array에 채운다. 대상 수가 많으면 비용이 커질 수 있고, 내부 탐색 범위는 엔진 구현과 조건에 따라 달라진다.

## 코드 예시

### 일회성 검색 (적합)

```cpp
void AMyGameMode::BeginPlay()
{
    Super::BeginPlay();
    TArray<AActor*> FoundSpawnActors;
    UGameplayStatics::GetAllActorsOfClass(
        GetWorld(), ASpawnPoint::StaticClass(), FoundSpawnActors);

    CachedSpawnPoints.Reset();
    for (AActor* Actor : FoundSpawnActors)
    {
        ASpawnPoint* SpawnPoint = Cast<ASpawnPoint>(Actor);
        if (IsValid(SpawnPoint))
        {
            CachedSpawnPoints.Add(SpawnPoint);
        }
    }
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

검색 결과는 임시 `TArray<AActor*> FoundSpawnActors`로 받고, `Cast<ASpawnPoint>`와 `IsValid()`를 통과한 항목만 멤버 `CachedSpawnPoints`에 넣는다. 검색을 다시 실행할 때는 캐시를 비운 뒤 채운다.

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

Class 검색과 Interface 검색은 필터 기준과 내부 탐색 경로가 다를 수 있다. 같은 비용이라고 가정하지 않고 반복 호출 경로는 프로파일링으로 확인한다.

## 주의할 점

- Tick이나 자주 실행되는 로직에서 습관적으로 `GetAllActorsOfClass`를 호출하는 것.
- 이미 참조를 가지고 있는 Actor에 대해 다시 Global Search를 하는 것.
- "Global Search를 쓰면 안 된다"고 일반화하는 것 — 호출 빈도와 데이터 변화 빈도를 기준으로 판단해야 한다.

## 정리

`GetAllActorsOfClass`는 World 범위의 검색 API이며, 초기화나 드문 이벤트처럼 호출 빈도가 낮을 때는 적합하지만 반복 호출이 필요하다면 Cache, Registry, Event 구조로 바꾸는 것을 먼저 검토해야 한다. 선택 기준은 API 이름이 아니라 검색 범위 × 호출 빈도 × 데이터 변화 빈도다.

## 관련 문서

- [Interface 기반 Actor 탐색](../2026-08-05/Interface%20기반%20Actor%20탐색.md)
- [Pointer와 Reference](../../../07/TIL/2026-07-13/Pointer와%20Reference.md)

## 참고 자료

- [Epic Games - GetAllActorsOfClass](https://dev.epicgames.com/documentation/en-us/unreal-engine/BlueprintAPI/Actor/GetAllActorsOfClass)
