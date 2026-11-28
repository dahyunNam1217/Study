# UPROPERTY 선언과 실제 Component 생성의 차이

## 궁금했던 점

`UPROPERTY`와 `CreateDefaultSubobject`를 거의 1:1로 연결해서 생각했다가, 다음 코드가 Component를 생성하는 코드가 아니라는 것을 확인했다.

```cpp
UPROPERTY(VisibleAnywhere)
TObjectPtr<UStaticMeshComponent> MeshComponent;
```

## 개념과 동작 방식

위 코드는 클래스에 `MeshComponent`라는 **참조 멤버**를 선언하고 Unreal Reflection System이 이 Property를 다룰 수 있게 할 뿐이다. `TObjectPtr`가 `UPROPERTY`로 선언되어 있으면 GC가 추적하는 Strong UObject Reference로 쓰일 수 있지만, 이것도 "참조를 어떻게 관리할 것인가"의 문제이지 "Object를 만드는 것"이 아니다.

실제 Component를 만드는 코드는 별도다.

```cpp
AMyActor::AMyActor()
{
    MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
}
```

세 가지 책임을 구분해야 한다.

```text
UPROPERTY / TObjectPtr  → 참조를 어떻게 관리할 것인가 (Reflection, GC, Editor/Blueprint 노출)
CreateDefaultSubobject   → Constructor에서 Object를 어떻게 만들 것인가 (Native Default)
NewObject                → Runtime에 Object를 어떻게 만들 것인가
RegisterComponent        → Component를 World에 어떻게 등록할 것인가
```

## 코드 예시

**선언만 하고 생성을 빠뜨리면** 이 참조는 null 상태로 시작한다 — UPROPERTY가 실패한 것이 아니라 Object 자체를 만들거나 할당하지 않은 것이다.

```cpp
UPROPERTY(VisibleAnywhere)
TObjectPtr<UStaticMeshComponent> MeshComponent; // 선언만 있음

AMyActor::AMyActor()
{
    // CreateDefaultSubobject 없음 → MeshComponent는 null로 시작
}

// 이후 MeshComponent->SetVisibility(false); 를 호출하면 문제 발생
```

디버깅할 때는 "UPROPERTY Specifier 문제인가"와 "실제 Object가 생성/할당되지 않았는가"를 구분해서 확인해야 한다.

## 세 가지 생성 경로 비교

| 경로 | 코드 | 값을 채우는 주체 | 대상 |
|---|---|---|---|
| Blueprint Assigned Reference | `UPROPERTY(EditDefaultsOnly) TObjectPtr<UStaticMesh> MeshAsset;` | 에디터/Blueprint에서 사용자가 지정 | 외부 Asset/Class Reference |
| Native DefaultSubobject | `Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));` | Constructor 코드 | Constructor부터 존재해야 하는 Default Component |
| Runtime NewObject | `RuntimeMesh = NewObject<UStaticMeshComponent>(this); RuntimeMesh->RegisterComponent();` | Runtime 코드 | 조건에 따라 동적으로 생기는 Object/Component |

`TSubclassOf<AWeapon> WeaponClass;`처럼 Class Reference나 `TObjectPtr<UStaticMesh> MeshAsset;`처럼 Asset Reference는 애초에 "이 Actor의 Component를 생성한다"는 의미가 아니라 "외부 Object를 참조한다"는 용도이므로, C++에서 값을 채워야 한다고 가정하면 안 된다.

Runtime Component는 생성만으로 끝나지 않는 경우가 많다. `RegisterComponent()`는 Component를 World에 등록하고 필요한 Rendering/Physics State를 만든다 — 이 단계를 빠뜨리면 Object는 존재하지만 실제로 동작하지 않는 상태가 될 수 있다.

## 언제 사용하는가

이 Property의 대상이 무엇인지로 결정한다.

1. Constructor부터 항상 존재해야 하는 Default Component인가? → `CreateDefaultSubobject`
2. Runtime에 조건부로 동적 생성할 UObject/Component인가? → `NewObject` (+ Component라면 `RegisterComponent`)
3. 외부에서 지정하는 Asset/Class/Object Reference인가? → Editor/Blueprint에서 값 지정, C++에서 생성 코드 불필요

## 헷갈리기 쉬운 부분

- `UPROPERTY`를 붙이면 Object가 자동으로 생성된다고 생각하는 것 — `UPROPERTY`는 생성을 하지 않는다.
- `TObjectPtr` 자체만으로 항상 GC Strong Reference가 된다고 생각하는 것 — `UPROPERTY`로 표시된 경우에만 그렇다.
- Runtime에 필요한 Component에 `CreateDefaultSubobject`를 쓰려는 것 — 이 함수는 Constructor 전용이며, Runtime에는 `NewObject`를 쓴다.
- Runtime Component를 만들고 `RegisterComponent()`를 잊는 것 — Object는 있지만 World에서 실제로 동작하지 않을 수 있다.
- Component(`UStaticMeshComponent`)와 Asset(`UStaticMesh`)을 같은 생성 규칙으로 취급하는 것 — 전자는 Component Object, 후자는 참조만 하면 되는 Asset Object다.

## 정리

`UPROPERTY`는 참조를 Reflection/GC/Editor 시스템에 등록하는 것이고, 실제 Object 생성은 `CreateDefaultSubobject`(Constructor) 또는 `NewObject`(Runtime, Component라면 `RegisterComponent`까지)가 담당하는 별개의 단계다. Property를 볼 때는 이 대상이 Native Default인지, Runtime 동적 생성인지, 외부 지정 Reference인지부터 구분해야 한다.

## 관련 문서

- [CreateDefaultSubobject와 Native Component](CreateDefaultSubobject와%20Native%20Component.md)
- [Pointer와 Reference](../../../07/TIL/2026-07-13/Pointer%EC%99%80%20Reference.md)

## 참고 자료

- https://dev.epicgames.com/documentation/unreal-engine/object-pointers-in-unreal-engine
