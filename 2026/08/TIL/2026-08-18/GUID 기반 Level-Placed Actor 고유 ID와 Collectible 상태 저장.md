# GUID 기반 Level-Placed Actor 고유 ID와 Collectible 상태 저장

## 공부하게 된 이유

같은 클래스의 Collectible이 레벨에 여러 개 있을 때 SaveGame에는 **각 인스턴스를 구분할 ID**가 필요하다.

```text
ACoinPickup
├─ Coin A ← 획득
├─ Coin B
└─ Coin C
```

이번 글에서는 **레벨에 미리 배치된 Collectible용 Custom `FGuid` 방식**을 정리한다.

> 이 방식만으로 모든 Actor의 Persistent ID 문제가 해결되는 것은 아니다. Runtime Spawn과 Editor Duplicate에는 별도의 정책이 필요하다.

## Custom FGuid

```cpp
UPROPERTY(VisibleInstanceOnly, Category = "Save")
FGuid CollectibleID;
```

`FGuid::NewGuid()`로 새로운 GUID를 만들 수 있다.

간단한 학습 예제:

```cpp
void ACollectibleBase::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);

    if (!CollectibleID.IsValid())
    {
        CollectibleID = FGuid::NewGuid();
    }
}
```

`OnConstruction()`은 **에디터에서 배치될 때뿐 아니라 Runtime Spawn 시에도 호출될 수 있다.**

따라서 이 코드는 `OnConstruction에서 GUID를 만들면 모든 Actor의 영구 ID가 해결된다`는 의미가 아니다.

---

## Level-Placed Actor에서 필요한 조건

목표는 다음과 같다.

```text
Level-Placed Collectible
        ↓
Custom FGuid 보유
        ↓
획득한 ID를 SaveGame에 저장
        ↓
다음 Load에서 동일 인스턴스 식별
```

이 설계가 성립하려면 같은 배치 Actor가 다음 실행에서도 같은 `CollectibleID`를 유지해야 한다.

실제 프로젝트에서는 최소한 다음을 검증해야 한다.

- Level 저장/재실행 후에도 ID가 유지되는가?
- Actor Duplicate 시 ID가 중복되지 않는가?
- Actor 삭제/재배치 시 기존 Save를 어떻게 처리할 것인가?

---

## Editor Duplicate 한계

다음 조건만으로는:

```cpp
if (!CollectibleID.IsValid())
{
    CollectibleID = FGuid::NewGuid();
}
```

이미 ID가 있는 Actor를 Editor에서 복제했을 때 복제본이 기존 프로퍼티 값을 함께 가질 가능성을 고려해야 한다.

```text
Coin A : ID 1234
        ↓ Duplicate
Coin B : ID 1234
```

따라서 프로덕션 수준에서는 예를 들어:

- Duplicate 시 새 ID 발급
- Editor Utility를 통한 ID 재생성
- Level 전체 ID 중복 검사
- Registry/Validation

같은 보완 정책이 필요하다.

이번 TIL에서는 이 부분을 **추가 검증이 필요한 한계**로 남긴다.

---

## Unreal ActorGuid와 구분

`AActor`에는 `GetActorGuid()`와 `GetActorInstanceGuid()`가 있지만 Epic API는 **Actor GUID가 Editor Build에서만 사용 가능**하다고 명시한다.

따라서 Shipping Runtime의 SaveGame 식별자로 그대로 의존하기보다 게임 저장용 Custom ID와 목적을 분리한다.

```text
ActorGuid
→ Editor 쪽 Actor 식별 정보

Custom CollectibleID
→ 게임 Save/Load 규칙용 ID
```

---

## 획득 상태 저장 / 복원

```cpp
SaveGameInstance->CollectedIDs.AddUnique(
    CollectibleID.ToString()
);
```

`AddUnique()`는 저장 배열의 중복 값을 방지한다. 다만 Overlap 자체가 중복 실행되는 원인을 해결하는 것은 아니다.

Load 후에는 현재 ID가 저장 목록에 있는지 확인한다.

```cpp
void ACollectibleBase::BeginPlay()
{
    Super::BeginPlay();

    if (!IsValid(SaveGameInstance))
    {
        return;
    }

    if (SaveGameInstance->CollectedIDs.Contains(
        CollectibleID.ToString()))
    {
        Destroy();
        return;
    }

    // 미획득 Collectible Runtime 등록 등
}
```

이 발췌는 `BeginPlay()` 전에 저장 데이터가 준비된 경우다. 비동기 로드가 늦게 끝날 수 있다면 완료 콜백에서 같은 복원 절차를 다시 적용한다.

SaveGame을 참조하는 판단은 Editor Construction 단계가 아니라 Runtime 초기화 흐름에서 처리한다.

---

## Runtime Spawn Actor는 별도 정책 필요

매 실행마다 Runtime Spawn 후 `NewGuid()`를 호출하면:

```text
실행 1: ABC
실행 2: XYZ
```

가 될 수 있어 과거 Save의 객체와 연결되지 않는다.

Runtime Spawn 객체의 Persistent ID가 필요하다면:

- Spawn 원본 데이터에 고정 ID 부여
- Data Asset / Data Table의 안정적인 Key 사용
- Save 데이터가 Spawn 상태를 복원
- 결정적으로 생성되는 Identifier 사용

등의 별도 설계를 검토해야 한다.

---

## 언제 사용하는가

- 동일 클래스의 개별 배치 인스턴스를 구분해야 한다면 Persistent ID가 필요하다.
- `NewGuid()`는 고유한 값을 만들지만 **Persistent Object Identity 전체를 해결하지는 않는다.**
- `OnConstruction()`은 Runtime Spawn에서도 호출될 수 있다.
- Editor Duplicate 시 Custom ID 중복 가능성을 검증한다.
- `ActorGuid`와 게임 Save용 ID의 역할을 구분한다.

## 정리

> GUID는 **고유한 값을 만드는 도구**이고, Persistent Identity는 그 값을 언제 만들고 보존하며 Duplicate/Spawn/삭제를 어떻게 처리할지까지 포함한 설계 문제다.

## 참고 자료

- Epic Games — `FGuid`  
  https://dev.epicgames.com/documentation/unreal-engine/API/Runtime/Core/FGuid
- Epic Games — `AActor::OnConstruction`  
  https://dev.epicgames.com/documentation/unreal-engine/API/Runtime/Engine/GameFramework/AActor/OnConstruction
- Epic Games — `AActor` (`GetActorGuid`, `GetActorInstanceGuid`)  
  https://dev.epicgames.com/documentation/unreal-engine/API/Runtime/Engine/AActor
