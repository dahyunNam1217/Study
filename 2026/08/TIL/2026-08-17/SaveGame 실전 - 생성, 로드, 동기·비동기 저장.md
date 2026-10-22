# SaveGame 실전: 생성, 로드, 동기·비동기 저장

## 공부하게 된 이유

`USaveGame`, `SlotName`, `UserIndex`를 실제 코드에서 어떻게 연결하는지 정리했다.

```text
SaveGame 객체 준비
        ↓
슬롯 존재 확인
        ↓
Load 또는 새 SaveGame 생성
        ↓
데이터 사용
        ↓
동기 / 비동기 저장
```

## SaveGame 객체 생성

```cpp
UMySaveGame* SaveGameInstance = Cast<UMySaveGame>(
    UGameplayStatics::CreateSaveGameObject(UMySaveGame::StaticClass())
);

if (!IsValid(SaveGameInstance))
{
    return;
}
```

`CreateSaveGameObject()`의 반환형은 `USaveGame*`이다. 따라서 `UMySaveGame`에 선언한 멤버를 사용하려면 실제 타입을 확인해 Cast한다.

> `CreateSaveGameObject()`가 내부적으로 `NewObject()`와 비교해 어떤 추가 처리를 수행하는지까지는 이번 학습에서 확인하지 않았다. 확인하지 않은 내부 구현은 이유로 단정하지 않는다.

SaveGame 객체를 여러 프레임에 걸쳐 멤버로 유지한다면 UObject 참조로 관리한다.

```cpp
UPROPERTY()
TObjectPtr<UMySaveGame> CurrentSaveGame;
```

---

## 저장 데이터 존재 확인과 Load

```cpp
const FString SlotName = TEXT("SaveSlot1");
const int32 UserIndex = 0;

if (UGameplayStatics::DoesSaveGameExist(SlotName, UserIndex))
{
    USaveGame* Loaded =
        UGameplayStatics::LoadGameFromSlot(SlotName, UserIndex);

    UMySaveGame* MySave = Cast<UMySaveGame>(Loaded);

    if (IsValid(MySave))
    {
        // 저장 데이터 적용
    }
}
```

중요한 구분:

```text
DoesSaveGameExist == true
        ↓
슬롯이 존재한다는 뜻

LoadGameFromSlot 성공
        ↓
별도로 결과 확인 필요
```

즉 **저장 파일 존재와 Load 성공은 같은 의미가 아니다.**

슬롯이 없다면 새 SaveGame 객체를 만들어 기본 상태로 시작할 수 있다.

---

## 동기 저장: SaveGameToSlot

```cpp
const bool bSuccess = UGameplayStatics::SaveGameToSlot(
    SaveGameInstance,
    SlotName,
    UserIndex
);
```

`SaveGameToSlot()`은 동기 방식이며 성공 여부를 `bool`로 반환한다.

Epic 문서에서는 작은 SaveGame이나 일시정지된 메뉴처럼 저장 중 프레임 끊김이 큰 문제가 되지 않는 경우에 사용할 수 있다고 설명한다.

---

## 비동기 저장: AsyncSaveGameToSlot

게임 플레이 중 자동 저장처럼 프레임 Hitch를 줄여야 하는 경우 비동기 저장을 우선 검토한다.

C++ API는 완료 Delegate를 포함한 **4개의 인자**를 받는다.

```cpp
FAsyncSaveGameToSlotDelegate SavedDelegate;

SavedDelegate.BindUObject(
    this,
    &AMyGameMode::HandleSaveComplete
);

UGameplayStatics::AsyncSaveGameToSlot(
    SaveGameInstance,
    SlotName,
    UserIndex,
    SavedDelegate
);
```

```cpp
void AMyGameMode::HandleSaveComplete(
    const FString& SavedSlotName,
    const int32 SavedUserIndex,
    bool bSuccess
)
{
    if (!bSuccess)
    {
        return;
    }

    // 저장 완료 후 처리
}
```

Epic API 기준으로 `AsyncSaveGameToSlot()`은 Game Thread에서 직렬화하고, Worker Thread에서 플랫폼 저장 작업을 수행한 뒤 완료 Delegate를 Game Thread에서 호출한다.

따라서 저장 완료 후 필요한 로직은 호출 다음 줄에서 완료됐다고 가정하지 않고 **완료 Delegate에서 처리**한다.

---

## 동기 / 비동기 선택 기준

| 상황 | 선택 |
|---|---|
| 작은 저장 데이터 | `SaveGameToSlot` 사용 가능 |
| 일시정지 메뉴에서 저장 | `SaveGameToSlot` 사용 가능 |
| 게임 플레이 중 자동 저장 | `AsyncSaveGameToSlot` 우선 검토 |
| 저장 완료 시점 확인 필요 | Async 완료 Delegate |

Epic은 일반적인 게임 저장에는 `AsyncSaveGameToSlot()`을 권장하며, 비동기 저장이 프레임 Hitch를 줄이는 데 도움이 된다고 설명한다.

---

## 전체 흐름

```text
DoesSaveGameExist?
   ┌────┴────┐
  Yes        No
   │          │
   ↓          ↓
Load       Create
   └────┬─────┘
        ↓
Cast + 유효성 확인
        ↓
게임 데이터 사용
        ↓
   ┌────┴─────────┐
SaveGameToSlot   AsyncSaveGameToSlot
                 + Completion Delegate
```

## 언제 사용하는가

- `USaveGame*` 반환값에서 자식 SaveGame 클래스 데이터를 사용할 때 Cast한다.
- `DoesSaveGameExist()`가 `true`여도 Load 결과를 별도로 검증한다.
- 게임 진행 중 저장에서는 비동기 저장을 우선 검토한다.
- 비동기 저장 후속 처리는 완료 Delegate에서 처리한다.
- 확인하지 않은 Engine 내부 구현은 추측해서 적지 않는다.

## 정리

> SaveGame의 핵심은 `Create → Load/Create 분기 → 데이터 사용 → Save`이며, 동기/비동기 저장은 **저장 시 게임 흐름을 멈춰도 되는가**를 기준으로 선택한다.

## 참고 자료

- Epic Games — Saving and Loading Your Game  
  https://dev.epicgames.com/documentation/unreal-engine/saving-and-loading-your-game-in-unreal-engine
- Epic Games — `UGameplayStatics::CreateSaveGameObject`  
  https://dev.epicgames.com/documentation/unreal-engine/API/Runtime/Engine/Kismet/UGameplayStatics/CreateSaveGameObject
- Epic Games — `UGameplayStatics::AsyncSaveGameToSlot`  
  https://dev.epicgames.com/documentation/unreal-engine/API/Runtime/Engine/UGameplayStatics/AsyncSaveGameToSlot
