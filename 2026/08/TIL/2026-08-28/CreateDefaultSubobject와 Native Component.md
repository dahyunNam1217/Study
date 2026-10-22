# CreateDefaultSubobject와 Native Component

## 궁금했던 점

`CreateDefaultSubobject`, `RootComponent`, `SetupAttachment`를 각각 따로 쓰다가, 이것들이 Constructor 안에서 "이 클래스의 기본 Component 구조를 어떻게 정의할 것인가"라는 하나의 흐름으로 이어진다는 것을 정리했다.

```text
Constructor
    ↓
CreateDefaultSubobject → Native Default Subobject 구성
    ↓
RootComponent / SetupAttachment → Scene 계층 정의
    ↓
Blueprint Child도 이 기본 구조를 상속
```

## 개념과 동작 방식

`CreateDefaultSubobject`는 UObject 파생 클래스의 Constructor에서 **Default Subobject를 구성할 때** 사용하는 API다. Epic 문서는 Runtime UObject 생성에는 `NewObject`, Constructor에서의 Default Subobject 생성에는 `CreateDefaultSubobject`를 구분해서 쓰도록 안내한다.

```cpp
AMyActor::AMyActor()
{
    MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
}
```

여기서 만든 Component는 "그냥 메모리에 만든 객체"가 아니라 **이 클래스의 기본 객체 구성(Default Subobject 구조)**에 포함된다. 그래서 Native Parent가 `Capsule`, `Mesh`, `HealthComponent`를 가지고 있으면, 이를 상속한 Blueprint Child도 그 기본 Component 구조를 그대로 물려받는다.

`TEXT("Mesh")`는 C++ Member 이름(`MeshComponent`)과는 별개인 **Subobject Name**이다. 둘을 같은 이름으로 쓰는 경우가 많지만 의미까지 같은 것은 아니다.

## 코드 예시

### RootComponent

Actor는 SceneComponent 계층의 기준이 되는 `RootComponent`를 가질 수 있다. Actor 자체가 Transform을 직접 보유하는 것이 아니라, RootComponent의 Transform이 Actor Transform의 기준이 된다.

```cpp
AMyActor::AMyActor()
{
    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);
}
```

RootComponent는 반드시 `USceneComponent` 계열이어야 한다 — `UActorComponent`는 Transform이 없어 Root가 될 수 없다.

```text
UActorComponent (HealthComponent 등) → Transform 없음 → Root 불가
USceneComponent (SceneComponent, BoxComponent, StaticMeshComponent 등) → Transform 있음 → Root 가능
```

`SetRootComponent(SceneRoot)`는 이 Actor가 소유한 SceneComponent를 Root로 명시적으로 지정하는 Actor API다("직접 대입보다 멀티스레드 안전성 때문에 낫다" 같은 설명은 확인된 근거가 없으므로 여기서는 다루지 않는다).

### SetupAttachment

`SetupAttachment`는 `USceneComponent`가 등록될 때 사용할 Attach Parent와 Socket을 미리 설정하는 API다. Owner Actor의 Constructor에서 사용하는 것이 일반적이며, Component가 아직 등록되지 않은 상태에서는 `AttachToComponent`보다 이 방식이 권장된다.

```cpp
AMyActor::AMyActor()
{
    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);

    MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
    MeshComponent->SetupAttachment(SceneRoot);
}
```

"RootComponent를 먼저 지정해야 SetupAttachment를 쓸 수 있다"는 규칙은 정확하지 않다. `SetupAttachment`가 요구하는 것은 유효한 `USceneComponent` Parent일 뿐이며, 먼저 Attach를 걸어두고 나중에 `SetRootComponent`를 호출하는 순서도 구조적으로 가능하다. 다만 가독성을 위해 보통 Root를 먼저 정하고 자식을 연결하는 순서를 쓴다.

### 계층 구조 예시

```cpp
AMyActor::AMyActor()
{
    SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
    SetRootComponent(SceneRoot);

    BodyMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BodyMesh"));
    BodyMesh->SetupAttachment(SceneRoot);

    WeaponMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("WeaponMesh"));
    WeaponMesh->SetupAttachment(BodyMesh);
}
```

```text
AMyActor
└─ SceneRoot
    └─ BodyMesh
        └─ WeaponMesh
```

여기서 Ownership(`AMyActor`가 셋 다 소유)과 Attachment(`BodyMesh`는 `SceneRoot`에, `WeaponMesh`는 `BodyMesh`에 붙음)는 다른 관계다. `HealthComponent` 같은 일반 `UActorComponent`는 Owner 관계는 가지지만 이 Scene Attachment 계층에는 들어가지 않는다.

## 판단 기준: 생성 책임을 어디에 둘 것인가

### Constructor + CreateDefaultSubobject를 쓰는 경우
클래스 자체의 기본 구조로 항상 존재해야 하는 Component. 이 클래스를 상속하는 모든 Blueprint Child가 공통으로 가져야 할 부품(Mesh, Capsule, 기본 HealthComponent 등).

### Runtime 생성(NewObject)을 쓰는 경우
게임 진행 중 조건에 따라 동적으로 생성해야 하는 Component. 이 경우 생성만으로 끝나지 않고 `RegisterComponent()`까지 필요한 경우가 많다(세부는 `UPROPERTY 선언과 실제 Component 생성의 차이` 참고).

## 헷갈리기 쉬운 부분

- `UPROPERTY`로 Property를 선언한 것과 `CreateDefaultSubobject`로 실제 Component를 만드는 것을 같은 기능으로 이해하는 것 — 전자는 참조 선언, 후자는 실제 구성이다.
- Runtime에 동적으로 필요한 Component에 `CreateDefaultSubobject`를 쓰려는 것 — 이 함수는 Constructor 전용이다.
- `UActorComponent`(예: `UHealthComponent`)에 `SetupAttachment`를 호출하려는 것 — 이 API는 `USceneComponent` 계열에서만 가능하다.
- C++로 Native Component를 추가했다고 기존 Blueprint Component의 Transform/Collision/Event 설정이 자동으로 안전하게 이전된다고 가정하는 것 — Blueprint Components Tree를 별도로 검증해야 한다.

## 프로젝트 메모

`NewObject`로 만든 Runtime Component에 `RegisterComponent`까지 실제로 적용해본 사례, `SetupAttachment`와 `AttachToComponent`의 Transform 처리 차이는 아직 직접 검증하지 않았다.

## 정리

`CreateDefaultSubobject`는 Constructor에서 클래스의 Default Subobject 구조를 정의하는 API이며, `RootComponent`(Actor Transform의 기준, `USceneComponent` 계열 필수)와 `SetupAttachment`(등록 전 Attach Parent 설정)로 그 계층을 구성한다. 생성 책임의 핵심 판단은 "이 Component가 클래스의 항상 존재하는 기본 구조인가(Constructor), 아니면 조건에 따라 동적으로 생기는 것인가(Runtime)"이다.

## 관련 문서

- [ActorComponent와 Component Architecture](../2026-08-26/ActorComponent와%20Component%20Architecture.md)
- [UPROPERTY 선언과 실제 Component 생성의 차이](UPROPERTY%20선언과%20실제%20Component%20생성의%20차이.md)

## 참고 자료

- https://dev.epicgames.com/documentation/en-us/unreal-engine/objects-in-unreal-engine
