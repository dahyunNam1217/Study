# Constructor / Construction / BeginPlay 차이

> Actor 생성 경로 전체(Placed vs Spawned, PostActorCreated 등)는 `Actor Lifecycle`에서 다룬다. 이 문서는 그중 가장 자주 헷갈리는 세 지점만 비교해서, "이 로직을 어디에 둘 것인가"를 빠르게 판단하기 위한 문서다.

## 공부하게 된 이유

"Constructor는 인스턴스당 1회, OnConstruction은 에디터용, BeginPlay는 모든 World 객체를 다 쓸 수 있는 시점"이라고 단순화했다가, 실제로는 각 시점마다 "무엇이 보장되는가"가 다르다는 것을 정리했다.

## 개념과 원리

| 구분 | Constructor | OnConstruction | BeginPlay |
|---|---|---|---|
| CDO 생성에 관여 | O | X | X |
| 반복 실행 가능성 | CDO/Instance 생성 시 | Editor에서 여러 번 재실행 가능 | 해당 Actor가 플레이에 진입할 때 |
| World/Game 상태 의존 | 피하는 것이 안전 | 신중하게 사용 | Runtime 초기화에 적합 |
| 대표 용도 | Default Subobject, 기본값 | Construction 결과 갱신 | Gameplay 관계 설정 |

세 함수 모두 "초기화"처럼 보이지만, 실제로는 서로 다른 것을 보장한다는 점이 핵심이다.

## 코드 예시

```cpp
// Constructor: 클래스 자체의 기본 구조
AMyActor::AMyActor()
{
    MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
    MaxHealth = 100.0f;
}

// OnConstruction: 현재 설정값으로 구성을 다시 계산 (반복 실행됨)
void AMyActor::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    if (MeshComponent) MeshComponent->SetRelativeScale3D(FVector(ScaleFactor));
}

// BeginPlay: 실제 Gameplay World에서 관계를 맺음
void AMyActor::BeginPlay()
{
    Super::BeginPlay();
    // Delegate Binding, Timer 시작 등
}
```

## 언제 사용하는가

로직을 어디에 둘지는 다음 세 질문으로 결정한다.

- **"이 로직이 클래스의 기본 구조인가?"** → Constructor. `CreateDefaultSubobject`, 기본값 설정처럼 특정 게임 세션 상태와 무관한 것만 둔다. `GetWorld()->GetAuthGameMode()`처럼 현재 세션에 의존하는 코드는 여기 두지 않는다.
- **"Editor에서 값이 바뀔 때마다 다시 반영되어야 하는가?"** → OnConstruction. 단, Construction은 여러 번 반복 실행될 수 있으므로 `Score++`, 아이템 지급, Save 기록처럼 반복될수록 결과가 달라지는 Side Effect는 여기 두면 안 된다.
- **"게임이 실제로 시작된 뒤에만 필요한가?"** → BeginPlay. Delegate Binding, Timer 시작, Runtime 참조 캐싱이 대표적이다. 다만 "BeginPlay 이후면 모든 것이 준비됐다"고 가정하지 않는다 — `GetAuthGameMode()`는 Client World에서 `nullptr`일 수 있고, Replication으로 오는 데이터는 BeginPlay 시점에 도착이 보장되지 않는다.

## 흔한 실수

- Constructor에서 실제 Gameplay World를 전제로 한 코드(`GetAuthGameMode()` 등)를 작성하는 것 — CDO/Instance 생성 Context와 실제 Gameplay World를 혼동하는 것이다.
- OnConstruction에 누적되는 Side Effect를 넣는 것 — Editor에서 값을 조금만 바꿔도 반복 실행되어 결과가 계속 달라진다.
- BeginPlay를 "모든 객체와 데이터가 준비 완료된 시점"으로 해석하는 것 — Net Role, Authority, Replication 도착 순서를 별도로 고려해야 한다.
- 호출 순서가 설계에 중요한데 추측만으로 판단하는 것 — `UE_LOG(LogTemp, Warning, TEXT("%s BeginPlay"), *GetName());`처럼 로그로 직접 확인하고, Placed/Spawned·Server/Client를 나눠서 검증한다.

## 실제 흐름에서 세 지점이 어떻게 이어지는가

런타임 `SpawnActor` 경로에서는 대략 다음 순서로 이어진다.

```text
PostActorCreated → ExecuteConstruction → OnConstruction → Component 초기화 → BeginPlay
```

Constructor는 이 흐름이 시작되기 전, CDO 또는 Instance가 만들어지는 단계에 이미 관여한 상태다. Placed Actor(레벨에 미리 배치된 Actor)는 에디터 작업 중에도 이 Construction 경로를 반복해서 타므로, "에디터에서 값 하나 바꿨는데 왜 OnConstruction이 또 실행되지?"라는 의문이 든다면 이 반복 실행이 정상 동작이라는 것을 먼저 확인한다.

## 정리

세 함수는 "언제 호출되는가"보다 "이 로직이 실행되기 위해 어떤 보장이 필요한가"로 구분하는 것이 실용적이다: 클래스 기본 구조는 Constructor, Editor 설정 반영(반복 실행 전제)은 OnConstruction, 실제 Gameplay 관계 형성은 BeginPlay이며, BeginPlay조차 모든 것이 준비됐다는 보장은 아니다.

## 관련 문서

- [Actor Lifecycle](../2026-08-24/Actor%20Lifecycle.md)
- [Unreal Gameplay Framework](../../../07/TIL/2026-07-24/Unreal%20Gameplay%20Framework.md)

## 참고 자료

- [Epic Games - actor lifecycle in unreal engine](https://dev.epicgames.com/documentation/unreal-engine/actor-lifecycle-in-unreal-engine)
