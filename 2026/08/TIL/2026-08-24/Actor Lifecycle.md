# Actor Lifecycle

## 공부하게 된 이유

[CDO](../../../07/TIL/2026-07-28/CDO와%20Class%20Defaults.md)와 [UObject 참조](../../../07/TIL/2026-07-28/UObject%20Reference와%20TObjectPtr.md)를 정리한 뒤 Actor가 만들어지고 끝나기까지의 흐름을 정리했다. 처음에는 `Constructor → OnConstruction → BeginPlay → Tick → EndPlay`로 외웠는데, 이것은 요약일 뿐이고 실제 경로는 **Actor가 어디서 왔는지**에 따라 달랐다.

## 레벨에 배치한 Actor와 Spawn한 Actor

```text
레벨에 저장된 Actor
Load → PostLoad → PreInitializeComponents → InitializeComponent → PostInitializeComponents → BeginPlay

SpawnActor로 만든 Actor
SpawnActor → PostActorCreated → ExecuteConstruction(OnConstruction)
→ PreInitializeComponents → InitializeComponent → PostInitializeComponents → BeginPlay
```

PIE에서 에디터 월드를 복제하는 경로는 디스크 로드와 다르다. 해당 Actor는 `PostDuplicate`를 거친 뒤 게임용 초기화·컴포넌트 초기화를 거쳐 `BeginPlay`에 들어간다.

| | 배치한 Actor | Spawn한 Actor |
|---|---|---|
| 로드 | `PostLoad` | 없음 |
| 생성 직후 Hook | 없음 | `PostActorCreated` |
| Construction | 에디터 작업 중 실행 | Spawn 과정에서 `OnConstruction` |
| Component 초기화 | `PreInitializeComponents → InitializeComponent → PostInitializeComponents` | 같음 |
| 게임 시작 | `BeginPlay` | `BeginPlay` |

## 단계별로 할 일

| 단계 | 질문 | 두는 것 | 두면 안 되는 것 |
|---|---|---|---|
| Constructor | 이 클래스의 기본 구조와 기본값은 무엇인가 | `CreateDefaultSubobject`, 기본값, Tick 여부 | 월드·GameMode·다른 Actor가 있다는 전제. CDO를 만들 때도 실행된다 |
| OnConstruction | 현재 설정값으로 구성을 다시 계산하면 무엇인가 | 설정값에 따른 Component 배치, 미리보기 | 점수 증가, 아이템 지급처럼 한 번만 일어나야 하는 일. 에디터에서 반복 실행된다 |
| BeginPlay | 게임이 시작된 뒤 필요한 것은 무엇인가 | 게임 상태 초기화, Delegate 연결, 타이머, 런타임 참조 | "모든 객체가 준비됐다"는 가정 |
| Tick | 매 프레임 확인이 정말 필요한가 | 시간에 따른 연속 변화 | 이벤트·타이머로 대체할 수 있는 확인 |
| EndPlay | 무엇을 정리해야 하는가 | Delegate 해제, 타이머 정리 | |

### BeginPlay에서도 준비되지 않은 것

`GetWorld()->GetAuthGameMode()`는 권한이 있는 World에서만 값이 있어 클라이언트에서는 `nullptr`이다. 복제 데이터가 언제 도착하는지도 BeginPlay와 별개다. 그래서 "BeginPlay 이후인가"와 함께 "이 코드는 어떤 World·역할에서 실행되는가", "필요한 상대가 실제로 준비됐다는 보장이 있는가"를 같이 본다. Don't Melt에서도 클라이언트의 GameState와 PlayerState가 늦게 도착해, UI는 재시도와 다시 연결로 기다리게 만들었다.

### Spawn 전에 값을 넣어야 할 때

Spawn한 Actor의 BeginPlay와 첫 복제 전에 값이 필요하면 `SpawnActorDeferred()`를 쓴다. Don't Melt의 유물은 `SpawnActorDeferred` → `InitializeServer()`로 ID와 상태 설정 → `FinishSpawning()` 순서로 만들어, 값이 비어 있는 유물이 잠깐이라도 월드에 나오지 않게 했다.

## EndPlay와 Destroyed는 다르다

`EndPlay()`는 `Destroyed`, `LevelTransition`, `EndPlayInEditor`, `RemovedFromWorld`, `Quit` 등 여러 이유로 불린다. `Destroyed()`는 명시적으로 Destroy될 때만 불려서, Level Streaming이나 PIE 종료에서는 불리지 않을 수 있다. 정리 로직은 더 넓은 경로를 덮는 `EndPlay()`에 둔다.

`Destroy()`도 C++ 메모리 해제가 아니다.

```text
Destroy 요청 → 게임플레이에서 제거 → EndPlay 등 종료 처리 → 이후 GC가 메모리 회수
```

## 호출 순서가 중요할 때

순서가 설계에 영향을 준다면 외운 흐름보다 로그로 확인한다. 배치한 Actor와 Spawn한 Actor 각각에 `Constructor`, `OnConstruction`, `PreInitializeComponents`, `PostInitializeComponents`, `BeginPlay` 로그를 넣고, 서버와 클라이언트를 나눠서 본다.

## 정리

- `Constructor → OnConstruction → BeginPlay`는 요약일 뿐이다. 배치한 Actor는 `PostLoad`, Spawn한 Actor는 `PostActorCreated → ExecuteConstruction` 경로를 탄다.
- BeginPlay 전에 Component 초기화 구간이 있다.
- `OnConstruction`은 반복 실행되므로 한 번만 일어나야 하는 일을 두지 않는다.
- `EndPlay`는 Destroy 외에도 레벨 전환, PIE 종료 등 여러 이유로 불린다.

## 관련 문서

- [Constructor / Construction / BeginPlay 차이](../2026-08-26/Constructor%20Construction%20BeginPlay%20차이.md)
- [ActorComponent와 Component Architecture](../2026-08-26/ActorComponent와%20Component%20Architecture.md)

## 참고 자료

- [Epic Games - Actor Lifecycle](https://dev.epicgames.com/documentation/en-us/unreal-engine/actor-lifecycle)
- [Epic Games - EEndPlayReason](https://dev.epicgames.com/documentation/unreal-engine/API/Runtime/Engine/EEndPlayReason__Type)
- [Epic Games - AActor::Destroy](https://dev.epicgames.com/documentation/unreal-engine/API/Runtime/Engine/AActor/Destroy)
