# ActorComponent와 Component Architecture

## 연결되는 개념

`Unreal 객체 계층과 UObject`에서 `UActorComponent`를 Transform이 없는 Component 계층의 기반 클래스로 정리했다. 기존에는 Component를 Actor에 모두 "부착한다"는 식으로 이해했지만, 실제로는 **Ownership / Registration / Attachment가 서로 다른 관계**다.

```text
기존 이해
Actor에 Component를 "부착"한다
        ↓
구조를 다시 분리
Ownership   : 이 Component의 Owner Actor는 누구인가?
Registration: 이 Component가 World에 등록되어 동작 가능한가?
Attachment  : 어떤 SceneComponent Transform 계층의 자식인가?
```

여기서는 이 세 관계를 분리해서 Component Architecture를 정리했다.

## 개념과 원리

Epic 문서에서 `UActorComponent`는 여러 종류의 Actor에 추가할 수 있는 **재사용 가능한 기능의 기반 클래스**로 설명된다.

```text
UObject
  └─ UActorComponent
       └─ USceneComponent
            └─ UPrimitiveComponent
```

각 계층의 핵심 차이는 다음과 같다.

```text
UActorComponent
- 재사용 가능한 기능
- 자체 Scene Transform 없음
- Attachment 계층의 노드가 아님

USceneComponent
- Transform 보유
- 다른 SceneComponent에 Attach 가능

UPrimitiveComponent
- SceneComponent 기능
- Rendering / Collision 등 물리적 표현 기능 추가
```

> 참고: [Epic Games - UActorComponent](https://dev.epicgames.com/documentation/unreal-engine/API/Runtime/Engine/UActorComponent)  
> 참고: [Epic Games - USceneComponent](https://dev.epicgames.com/documentation/unreal-engine/API/Runtime/Engine/USceneComponent)

## 소유 관계 (Ownership)

Component는 자신을 관리하는 Owner Actor를 가진다.

```cpp
AActor* Owner = MyComponent->GetOwner();
```

예를 들어:

```text
ADMPlayerCharacter
├─ HealthComponent
├─ StateComponent
└─ WeaponComponent
```

여기서 세 Component의 Owner는 모두 `ADMPlayerCharacter`가 될 수 있다.

Ownership은 **"Transform 부모가 누구인가"와 다른 관계**다.

```text
HealthComponent
Owner = ADMPlayerCharacter
AttachParent = 없음

Character Mesh
Owner = ADMPlayerCharacter
AttachParent = Capsule / Root 계층

Weapon Mesh
Owner = ADMPlayerCharacter
AttachParent = Character Mesh
```

`UActorComponent` 자체는 Transform을 가지지 않으므로 `HealthComponent`나 `InventoryComponent`처럼 논리 기능만 담당하는 Component에는 Attachment 개념이 없다.

### Ownership / Registration / Attachment 구분

#### 1) Ownership

```text
Component → Owner Actor
```

- `GetOwner()`로 접근한다.
- Component의 Gameplay 문맥을 제공한다.

#### 2) Registration

```text
Component → World에 등록
```

`RegisterComponent()`는 Component를 등록하고, 필요한 경우 Rendering/Physics State를 생성한다. Epic API 문서상 등록 과정에서 Component는 Owner Actor의 Component 목록에도 포함된다.

```cpp
RuntimeComponent->RegisterComponent();
```

> 참고: [Epic Games - UActorComponent::RegisterComponent](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/UActorComponent/RegisterComponent)

#### 3) Attachment

```text
SceneComponent → SceneComponent
```

Attachment는 Transform 계층의 관계이므로 `USceneComponent`부터 존재한다.

```cpp
WeaponMesh->SetupAttachment(CharacterMesh);
```

`SetupAttachment()`는 보통 생성자나 등록 전에 부모를 지정할 때 쓴다. 이미 등록한 컴포넌트를 런타임에 붙일 때는 `AttachToComponent()`와 원하는 Transform 규칙을 사용한다.

즉 다음 표현은 구분해야 한다.

```text
HealthComponent가 Character에 "소유된다"   O
HealthComponent가 Character에 "Attach된다" X

WeaponMesh가 Character에 "소유된다"        O
WeaponMesh가 Mesh에 "Attach된다"            O
```

## ActorComponent의 생명주기

Component도 자체 Lifecycle을 가진다. 다만 Actor와 연결되어 있기 때문에 Actor Lifecycle과 함께 보아야 한다.

대표적인 런타임 흐름은 다음처럼 이해할 수 있다.

```text
Component 생성
        ↓
OnComponentCreated (생성 경로에 따라)
        ↓
RegisterComponent
        ↓
InitializeComponent
        ↓
BeginPlay
        ↓
TickComponent (등록되어 있고 bCanEverTick 및 Tick 활성화 조건을 충족할 때)
        ↓
EndPlay
        ↓
Unregister / Destroy
```

여기서 중요한 것은 "`InitializeComponent()`는 무조건 모든 Component에서 호출된다"라고 단정하지 않는 것이다.

Component 활성화 상태와 Tick 활성화는 구분한다. `Activate()`가 모든 컴포넌트의 Tick을 보장하지 않는다.

Epic API 문서 기준으로 `InitializeComponent()`는:

- Component가 Registered 상태여야 하고
- `bWantsInitializeComponent`가 true여야 하며
- Actor/Level 초기화 시점에 `BeginPlay`보다 먼저 수행된다.

> 참고: [Epic Games - UActorComponent::InitializeComponent](https://dev.epicgames.com/documentation/unreal-engine/API/Runtime/Engine/Components/UActorComponent/InitializeComponent)

또한 Component의 등록은 Editor와 Runtime 양쪽에서 일어날 수 있으므로, `RegisterComponent = BeginPlay 직전 한 번만 호출되는 함수`처럼 이해하면 안 된다. Unregister 후 다시 Register될 수도 있다.

## 왜 Component로 기능을 나누는가

Actor 하나에 모든 기능을 넣으면 클래스의 책임이 빠르게 커진다.

```text
ADMPlayerCharacter
- 이동
- 체력
- 상태
- 무기
- 팀
- 사망
- UI 알림
- 네트워크 처리
...
```

기능 단위 Component로 분리하면 다음처럼 책임을 구분할 수 있다.

```text
ADMPlayerCharacter
├─ UDMHealthComponent
├─ UDMStateComponent
├─ UDMWeaponComponent
└─ UDMTeamComponent
```

이 구조의 장점은 단순히 "파일을 여러 개로 나눈다"가 아니다.

- 각 기능의 상태 소유자가 명확해진다.
- 다른 Actor에도 동일 기능을 재사용할 수 있다.
- Actor 본체가 모든 세부 상태를 직접 관리하지 않아도 된다.
- 특정 기능이 필요 없는 Actor에는 해당 Component를 두지 않을 수 있다.

이것이 Unreal에서 Composition을 활용하는 실질적인 이유다.

## 판단 기준: 언제 Component로 분리하는가

다음 질문으로 판단할 수 있다.

### Actor의 정체성인가, 재사용 가능한 기능인가?

```text
"이 Actor가 Character인가?"       → 상속 계층
"이 Actor가 체력을 가지는가?"      → Component 후보
"이 Actor가 팀 정보를 가지는가?"   → Component 후보
```

### 다른 Actor에서도 재사용될 수 있는가?

플레이어와 몬스터가 모두 체력 시스템을 쓴다면 `HealthComponent`로 분리할 근거가 강하다.

### 독립적인 상태와 규칙을 가지는가?

Health, State, Weapon처럼 별도의 상태와 함수가 충분히 존재한다면 Component로 분리했을 때 책임이 더 명확해진다.

### 분리 이후 의존성이 더 복잡해지지는 않는가?

Component를 많이 만드는 것 자체가 목표가 아니다.

```text
AComponent → BComponent → CComponent → DComponent
```

처럼 서로를 강하게 참조하기 시작하면 Actor 하나에 있던 복잡성이 Component 사이의 의존성으로 이동할 뿐이다.

따라서 **책임 분리와 의존성 관리가 함께 이루어져야 한다.**

## 정리

- `UActorComponent`의 핵심 관계는 Ownership이며, 모든 Component를 "Attach한다"고 표현하면 안 된다.
- Registration은 Component가 World에서 동작할 수 있도록 등록하는 과정이다.
- Attachment는 Transform 계층 관계이므로 `USceneComponent`부터 존재한다.
- `UActorComponent → USceneComponent → UPrimitiveComponent`로 갈수록 Transform, Rendering/Collision 기능이 추가된다.

## 관련 개념

- [Unreal 객체 계층과 UObject](../../../07/TIL/2026-07-24/Unreal%20%EA%B0%9D%EC%B2%B4%20%EA%B3%84%EC%B8%B5%EA%B3%BC%20UObject.md)
- [Actor Lifecycle](../2026-08-24/Actor%20Lifecycle.md)
- [Scope와 접근 제어](../../../07/TIL/2026-07-13/Scope%EC%99%80%20%EC%A0%91%EA%B7%BC%20%EC%A0%9C%EC%96%B4.md)
- [CreateDefaultSubobject](../2026-08-28/CreateDefaultSubobject와%20Native%20Component.md)
- RegisterComponent
- GetOwner
- SetupAttachment

## 추가로 확인할 내용

- Actor BeginPlay와 Component BeginPlay의 실제 호출 관계를 로그로 확인
- Runtime에 `NewObject`로 Component를 만든 뒤 `RegisterComponent`까지 수행하는 흐름 실험
- `USceneComponent`의 Attach/Detach Transform Rule 정리
