# Unreal SaveGame 시스템 구조

## 문제

`UPROPERTY와 Property System`에서 `SaveGame` Specifier를 "저장할 Property를 표시하는 Flag"로 정리했는데, 이것을 실제 저장 흐름과 연결하면 서로 반대되는 두 오해가 생긴다.

```text
오해 1: UPROPERTY(SaveGame)은 USaveGame 파생 클래스 안에서만 의미 있다
오해 2: Actor에 UPROPERTY(SaveGame)만 붙이면 SaveGameToSlot이 그 값을 자동으로 저장해준다
```

둘 다 틀렸다. 실제로는 서로 독립된 두 시스템이 있다.

```text
A. USaveGame Object를 Slot에 저장하는 기본 GameplayStatics Workflow
B. SaveGame Property Flag를 이용하는 Property 선택형 Custom Serialization
```

## 구조

### A. USaveGame Container Workflow

`USaveGame`은 저장하고 싶은 Data를 개발자가 명시적으로 모아두는 Container다 — 현재 World Object 전체를 자동 Snapshot하는 시스템이 아니다.

```cpp
UCLASS()
class UMySaveGame : public USaveGame
{
    GENERATED_BODY()
public:
    UPROPERTY()
    int32 PlayerLevel = 1;

    UPROPERTY()
    TArray<FGuid> CollectedIDs;
};
```

```text
Save: World Runtime State → (개발자가 값 추출) → UMySaveGame → SaveGameToSlot → Platform Save Slot
Load: Platform Save Slot → LoadGameFromSlot → USaveGame* → Cast<UMySaveGame> → Runtime Object에 재적용
```

`SlotName`은 Save Entry를 식별하는 값이며, 여러 곳에 문자열을 반복하는 대신 상수나 SaveManager로 중앙 관리하면 Slot Name 불일치를 예방할 수 있다. `UserIndex`는 플랫폼 사용자 식별용 값으로, "콘솔 전용이고 PC에서는 의미 없다"고 단정하지 말고 실제 Platform Account System 도입 시 매핑을 확인해야 한다(단일 사용자 학습 프로젝트라면 `0`으로 고정 가능). Sync(`SaveGameToSlot`) vs Async(`AsyncSaveGameToSlot`)의 구체적인 사용법, 존재 확인(`DoesSaveGameExist`), 생성(`CreateSaveGameObject`) 흐름은 `SaveGame 실전` 문서에서 다룬다.

### B. SaveGame Property Flag 기반 Custom Serialization

Epic Property 문서는 `SaveGame` Specifier를 "checkpoint/save system에서 Property 단위로 명시적으로 포함시키기 위한 Flag"로 정의하며, 이를 읽고 쓰기 위한 Proxy Archiver를 사용할 수 있다고 설명한다.

```cpp
UCLASS()
class AMyDoor : public AActor
{
    GENERATED_BODY()
public:
    UPROPERTY(SaveGame)
    bool bIsOpen = false; // Save 대상으로 선택

    UPROPERTY()
    TObjectPtr<UParticleSystem> TempEffect; // Runtime Presentation, 제외
};
```

이 Flag가 붙었다고 `SaveGameToSlot`이 World 전체를 검색해서 자동으로 값을 수집하지는 않는다. 개발자가 별도의 Save System에서 다음을 직접 설계해야 한다.

```text
어떤 Actor를 저장할 것인가?
→ 그 Actor를 어떻게 Serialize할 것인가?
→ 어떤 ID로 다시 매칭할 것인가?
→ 결과를 어디에 담을 것인가?
```

```text
ISavable Interface → Savable Actor 수집 → PersistentID → SaveGame-aware Archive
→ Actor Serialized Bytes → USaveGame의 ActorRecords
```

Savable Actor를 찾는 방법(`GetAllActorsWithInterface` vs Registry)의 판단 기준은 `Interface 기반 Actor 탐색`에서 다룬 것을 그대로 적용한다.

Custom Archive는 개념적으로 다음과 같은 형태를 가진다.

```cpp
struct FMySaveGameArchive : public FObjectAndNameAsStringProxyArchive
{
    FMySaveGameArchive(FArchive& InnerArchive)
        : FObjectAndNameAsStringProxyArchive(InnerArchive, true)
    {
        ArIsSaveGame = true;
    }
};
// Actor->Serialize(Archive);
```

이 프로젝트에서는 이 방식을 실제로 구현/검증하지 않았으므로, 구조 이해용 참고로만 남긴다.

## 왜 이렇게 나뉘는가

Epic의 `SaveGameToMemory()` 문서는 `USaveGame` Object를 저장할 때 **all non-transient properties**를 기록하며, **SaveGame Property Flag는 검사하지 않는다**고 명시한다.

```text
USaveGame Container 안의 UPROPERTY
→ SaveGame Flag 유무와 무관하게 non-transient면 저장 대상

일반 Actor의 UPROPERTY(SaveGame)
→ USaveGame Workflow와 무관, Custom Archive를 직접 만들어야 의미가 생김
```

`UPROPERTY(Transient)`가 기본 SaveGame Object 직렬화에서 제외되는 것도 같은 원리다 — "SaveGame Flag가 없으면 저장 안 됨"이 아니라 "Transient면 제외됨"이 정확한 규칙이다.

## 책임

| 구분 | USaveGame Container (A) | UPROPERTY(SaveGame) 기반 Custom Serialization (B) |
|---|---|---|
| 목적 | 저장 Data Schema를 명시적으로 정의 | UObject/Actor Property 중 저장 대상 선택 |
| 데이터 이동 | 개발자가 World → SaveGame으로 복사 | Custom Serialize 경로에서 Property 처리 |
| 저장 대상 선택 | SaveGame Class에 Member 정의 | Property에 `SaveGame` Flag |
| 자동 World Actor 수집 | X | X |
| Persistent Actor ID | 필요 시 별도 설계 | 복원 시 일반적으로 별도 필요 |

두 방식은 경쟁 관계가 아니며 함께 쓸 수 있다 — A로 전체 Slot 구조를 관리하면서, 그 안에 B로 구성한 개별 Actor Record를 담는 식의 조합도 가능하다.

## 언제 사용하는가

### A(명시적 Container)를 쓰는 경우
저장할 데이터의 종류가 적고 구조가 단순할 때. Save Data Schema가 명확해서 Debugging이 쉽다는 장점이 있다.

### B(Property Flag + Custom Archive)를 검토하는 경우
Door, Chest, Puzzle, Enemy Spawn State, Checkpoint, Quest Actor처럼 **여러 Actor Type이 각자 다른 Property를 저장해야 할 때**. A만으로 확장하면 Actor마다 Save Struct를 수동으로 작성하고 값을 복사하는 코드가 계속 늘어난다. 이 시점에 Persistent ID + `ISavable` + `UPROPERTY(SaveGame)` + Custom Archive 같은 일반화된 구조를 검토할 가치가 생긴다.

```text
작은 시스템                    → 명시적 Save Data (A)
규모 증가 + 반복 Serialization → Property Flag 기반 일반화 (B) 검토
```

## 구현 예시: Collectible Save

현재 프로젝트 규모에서는 A만으로 충분하다.

```cpp
UCLASS()
class UCollectibleSaveGame : public USaveGame
{
    GENERATED_BODY()
public:
    UPROPERTY()
    TArray<FGuid> CollectedIDs;
};
```

```text
Collectible이 PersistentID 보유 → 획득 시 CollectedIDs에 ID 추가 → USaveGame 저장
→ Load 시 ID 기준으로 World Collectible 상태 복원
```

Collectible 상태 몇 개만 저장하는 상황에서 Actor Property를 Binary Serialize하는 Custom System(B)까지 도입하는 것은 과도하다. 저장 대상 Actor 종류가 늘어나기 시작하면 그때 B로의 전환을 재검토한다.

## 헷갈리기 쉬운 부분

- `UPROPERTY(SaveGame)`을 붙이기만 하면 `SaveGameToSlot`이 그 Actor를 자동으로 찾아 저장해준다고 가정하는 것 — Save 대상 수집, Serialize, ID 매칭은 전부 별도로 설계해야 한다.
- `USaveGame` 안의 값이 저장되려면 `SaveGame` Flag가 필요하다고 착각하는 것 — `SaveGameToMemory()`는 Flag가 아니라 non-transient 여부만 본다.
- 저장 대상 Actor가 하나뿐인 초기 단계에서 곧바로 B(Custom Archive + ISavable) 구조부터 설계하는 것 — 규모가 작을 때는 A가 더 단순하고 Debugging하기 쉽다.
- SlotName 문자열을 여러 파일에 중복해서 하드코딩하는 것 — 저장/로드 시점의 오타로 Slot이 어긋날 수 있다.

## 프로젝트 메모

Custom Archive(B) 방식의 실제 구현/검증, `SaveGame` Flag가 있는/없는 Property의 Serialization 결과 비교, Save Data Version Field 추가 및 오래된 Save File Migration 정책은 아직 다루지 않았다.

## 정리

`USaveGame`은 개발자가 저장할 값을 명시적으로 모아두는 Container이고, `UPROPERTY(SaveGame)`은 그것과 무관하게 Custom Archive에서 Property 단위 저장 대상을 표시하는 별개의 Flag다. `SaveGameToMemory()`가 검사하는 것은 SaveGame Flag가 아니라 non-transient 여부라는 것이 이 둘이 분리되는 근거이며, 저장 대상 Actor 종류가 적을 때는 A, 여러 Actor Type이 각자 저장 Property를 가지게 되면 B로의 일반화를 검토한다.

## 관련 문서

- SaveGame 실전 (Slot/UserIndex API, Sync/Async 사용법)
- [Interface 기반 Actor 탐색 (Savable Actor를 찾는 방법)](../2026-08-05/Interface%20기반%20Actor%20탐색.md)
- [UPROPERTY와 Property System (SaveGame/Transient Specifier)](../../../07/TIL/2026-07-27/UPROPERTY%EC%99%80%20Property%20System.md)

## 참고 자료

- https://dev.epicgames.com/documentation/unreal-engine/saving-and-loading-your-game-in-unreal-engine
- https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/UGameplayStatics/SaveGameToMemory
