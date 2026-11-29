# Unreal 객체 계층과 UObject

## 연결되는 개념

`Unreal 클래스 네이밍과 타입 Prefix`에서:

```text
A
→ Actor 계열

U
→ UObject 계열
```

이라는 Naming Convention을 봤다.

하지만 실제 객체 관계를 이해할 때는 **상속 관계 하나만 보면 부족하다.**

이 네 가지 관계를 나눠서 정리했다.

```text
1. Inheritance
2. UObject Outer
3. Actor / Component Ownership
4. Scene Attachment
```

이 네 관계를 모두 "`소유한다 / 붙어 있다`"라고 표현하면 Component와 Network 구조를 이해할 때 혼동이 생긴다.

> 참고  
> Epic Games - Objects  
> https://dev.epicgames.com/documentation/en-us/unreal-engine/objects-in-unreal-engine  
>
> Epic Games - Actors  
> https://dev.epicgames.com/documentation/en-us/unreal-engine/actors-in-unreal-engine

## 관계 1: Inheritance

대표 상속 구조:

```text
UObject
├─ AActor
│  ├─ APawn
│  │  └─ ACharacter
│  └─ AController
│     ├─ APlayerController
│     └─ AAIController
│
└─ UActorComponent
   └─ USceneComponent
      └─ UPrimitiveComponent
```

이 관계가 답하는 질문:

```text
"이 Type은 어떤 Base Type의 기능을 물려받는가?"
```

다.

예:

```text
ACharacter is-a APawn
APawn is-a AActor
USceneComponent is-a UActorComponent
```

## UObject

`UObject`는 Unreal Object System의 핵심 Base Class다.

대표 기능:

```text
Reflection
Serialization
Garbage Collection 연동
Runtime Type Information
Property System
```

하지만 UObject 자체는:

```text
World Transform
Actor Spawn
Scene Attachment
```

를 의미하지 않는다.

즉:

```text
UObject
= Unreal 관리 객체 기반

AActor
= World Gameplay Object
```

로 구분한다.

## AActor와 Transform

`AActor`는 World에 Spawn/배치할 수 있는 Gameplay Object다.

다만 "`AActor 자체가 독립 Transform Storage를 가진다`"고 단순화하기보다, 일반적인 Actor Transform은 **RootComponent인 USceneComponent의 Transform을 통해 표현된다**고 이해하는 편이 정확하다.

```text
AActor
└─ RootComponent : USceneComponent
       └─ World / Relative Transform
```

Actor의:

```cpp
GetActorLocation();
SetActorTransform(...);
```

같은 API는 이 Scene Root 구조와 연결된다.

## UActorComponent: Actor에 "Attach"되는 것이 아니다

기존 표현:

```text
UActorComponent
→ Actor에 Attach
```

는 수정해야 한다.

`UActorComponent`는 Actor 기능을 구성하는 Base Component지만 **Transform과 Scene Attachment Hierarchy는 없다.**

Epic 문서:

```text
UActorComponent
→ 특정 Actor와 연관
→ World의 특정 위치를 갖지 않음

USceneComponent
→ Transform을 가짐
→ 다른 SceneComponent와 Hierarchical Attachment 가능
```

따라서:

```text
Actor
owns / contains
UActorComponent
```

와:

```text
USceneComponent
attaches to
USceneComponent
```

를 분리한다.

## 관계 2: UObject Outer

모든 UObject는 `Outer` 관계를 가진다.

```cpp
UObject* Outer =
    MyObject->GetOuter();
```

Epic API의 `GetOuter()`는:

```text
"이 Object가 reside하는 UObject"
```

를 반환한다고 설명한다.

Outer는 다음과 같은 UObject Object Path/Containment Context와 관련된다.

```text
Package
└─ Object
   └─ Subobject
```

예:

```text
Actor
└─ Native Component
```

에서 Component의 Outer Chain을 따라 Actor를 찾을 수 있다.

하지만:

```text
Outer
=
AActor::Owner
=
Scene AttachParent
```

로 동일시하면 안 된다.

## 관계 3: Actor Owner / Component Owner

### AActor::Owner

Actor에는 별도의 Gameplay/Network Owner 관계가 있다.

```cpp
AActor* Owner =
    GetOwner();
```

Epic API에서는 Actor Owner가 특히 Network Replication에서 사용된다고 설명한다.

예:

```text
PlayerController
owns
Pawn / Weapon
```

이 관계는 RPC Owning Connection과 연결될 수 있다.

### UActorComponent::GetOwner

Component는 자신과 연관된 Owning Actor를 가져올 수 있다.

```cpp
AActor* OwnerActor =
    Component->GetOwner();
```

Epic API는 Component의 Outer Chain을 따라 Owning Actor를 찾는다고 설명한다.

따라서:

```text
UObject Outer
→ 객체의 containment context

AActor Owner
→ Actor의 gameplay/network ownership

Component Owner
→ Component가 속한 Actor
```

로 분리한다.

## 관계 4: Scene Attachment

`USceneComponent`부터 Transform과 Attachment 관계가 존재한다.

```cpp
MeshComponent->SetupAttachment(
    RootComponent
);
```

구조:

```text
RootSceneComponent
└─ MeshComponent
   └─ WeaponSocketComponent
```

이 관계가 답하는 질문:

```text
"어떤 Component Transform을 Parent로 따라가는가?"
```

다.

API:

```cpp
GetAttachParent();
GetAttachmentRoot();
```

즉:

```text
Ownership
→ 누구의 기능인가?

Attachment
→ 누구의 Transform Hierarchy를 따라가는가?
```

는 다른 관계다.

## 네 관계를 하나의 예로 보기

Character:

```text
[Inheritance]
ACharacter
is-a
APawn

[Outer / Component Owner]
ADMPlayerCharacter
contains
UHealthComponent

[Scene Attachment]
CapsuleComponent
└─ SkeletalMeshComponent

[Network/Game Owner]
PlayerController
owns / possesses
Player Character
```

여기서 `UHealthComponent`는 Character의 기능이지만:

```text
Transform Attachment 대상
```

은 아니다.

반면 `SkeletalMeshComponent`는:

```text
Character 소유 Component
+
SceneComponent
+
Root/Capsule에 Attachment
```

관계가 동시에 존재한다.

## APawn과 Controller

`APawn`은 Controller가 Possess할 수 있는 Actor다.

```text
PlayerController
→ Human Player의 의지/입력

AIController
→ AI Logic의 Controller

Controller
→ Possess
→ Pawn
```

Player와 AI를 모두 `PlayerController`로 설명하지 않는다.

Epic Gameplay Framework는 Controller를 크게:

```text
PlayerController
AIController
```

로 분리한다.

## ACharacter

`ACharacter`는 `APawn`의 Specialized Type이다.

기본적으로:

```text
CapsuleComponent
SkeletalMeshComponent
CharacterMovementComponent
```

등 Character Gameplay에 필요한 구성을 제공한다.

따라서:

```text
Pawn
= 조종 가능한 World Agent

Character
= humanoid-style movement/representation을 위한 Pawn specialization
```

정도로 이해한다.

## 관계 판단표

| 질문 | 관계 |
|---|---|
| 이 Type은 어떤 Base Type인가? | Inheritance |
| 이 UObject는 어떤 Object Context 안에 있는가? | Outer |
| 이 Actor의 Gameplay/Network Owner는 누구인가? | `AActor::Owner` |
| 이 Component는 어느 Actor에 속하는가? | `UActorComponent::GetOwner` |
| 이 SceneComponent는 어느 Transform Parent를 따르는가? | Attachment |
| 누가 Pawn을 조종하는가? | Possession |

## 정리

- Unreal 객체 구조는 Inheritance 하나만으로 설명할 수 없다.
- `UActorComponent`는 Actor의 기능 Component이지만 Transform/Attachment 관계는 `USceneComponent`부터 존재한다.
- Actor의 Transform은 일반적으로 Root SceneComponent를 통해 표현된다.
- `Outer`, `AActor::Owner`, `Component Owner`, `Scene Attachment`, `Possession`은 모두 다른 관계다.

## 관련 개념

- [AddUObject와 FDelegateHandle](../../../08/TIL/2026-08-04/AddUObject%EC%99%80%20FDelegateHandle.md)
- Class Prefix
- C++ Inheritance
- [ActorComponent](../../../08/TIL/2026-08-26/ActorComponent%EC%99%80%20Component%20Architecture.md)
- SceneComponent
- Controller / Pawn

## 추가로 확인할 내용

- Component의 `GetOuter()` / `GetOwner()` 결과 로그 비교
- SceneComponent의 `GetAttachParent()`와 Owner 차이 확인
- PlayerController → Pawn Owner/Possession 관계 로그 확인
