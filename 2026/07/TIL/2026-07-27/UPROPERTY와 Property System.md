# UPROPERTY와 Property System

## 궁금했던 점

`UPROPERTY()`를 "Blueprint에 변수를 보여주는 매크로" 하나로 뭉뚱그렸다가, 실제로는 Editor Exposure, Blueprint Exposure, GC Reference Tracking, Serialization, Replication, 그리고 UMG 같은 Specialized Metadata까지 서로 다른 축을 각각의 Specifier가 제어한다는 것을 확인했다.

## 개념과 동작 방식

`UPROPERTY()`의 기본 역할은 해당 Member를 Unreal의 reflected Property System에 등록하는 것이다.

```cpp
UPROPERTY()
int32 CurrentHealth;
```

빈 `UPROPERTY()`도 Reflection에 등록되어 일반 UObject 직렬화와 객체 참조 추적에 참여할 수 있다. 에디터 노출과 복제, SaveGame 속성 필터는 각 기능의 조건과 Specifier가 따로 있다.

```text
1. Editor Exposure       — Details Panel에 언제 보이고 수정 가능한가
2. Blueprint Exposure    — Blueprint Graph에서 Get/Set 가능한가
3. GC Reference Tracking — GC가 이 Reference를 추적하는가
4. Serialization         — Save/Checkpoint에 포함되는가
5. Replication           — Server → Client로 값이 전달되는가
6. Specialized Metadata  — UMG Binding 등 특정 Framework 전용 연결
```

## 코드 예시

### 축 1: Editor Exposure

```cpp
UPROPERTY(EditDefaultsOnly)
float SprintSpeed; // Class Default에서만 조절

UPROPERTY(EditInstanceOnly)
FString InstanceLabel; // 배치된 Instance마다 조절
```

`EditAnywhere`/`EditDefaultsOnly`/`EditInstanceOnly`(및 Visible 계열)는 Details Panel에서 "언제 보고 수정할 수 있는지"만 제어한다.

### 축 2: Blueprint Exposure

```cpp
UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
float MaxHealth; // Class Defaults에서는 수정, Blueprint Runtime Graph에서는 Get만
```

Editor에서 수정 가능한지와 Blueprint Graph에서 읽고 쓸 수 있는지는 다른 축이므로, `EditDefaultsOnly` + `BlueprintReadOnly`처럼 서로 다른 권한을 조합할 수 있다.

### 축 3: GC Reference Tracking

```cpp
UPROPERTY()
TObjectPtr<UHealthComponent> HealthComponent; // GC-tracked Strong Reference
```

"UPROPERTY = 모든 타입을 GC로 보호"는 아니다. GC Reference 의미는 UObject Reference Property에서만 중요하며, `TWeakObjectPtr`/`TSoftObjectPtr`처럼 `UPROPERTY`를 지원해도 대상을 Strong하게 유지하지 않는 Pointer Type도 있다. 따라서 GC 의미는 Specifier와 Pointer Semantics를 함께 봐야 한다.

### 축 4: Serialization

```cpp
UPROPERTY(Transient)
float RuntimeOnlyValue; // Persistent Serialization에서 제외

UPROPERTY(SaveGame)
bool bDoorOpened; // Save/Checkpoint System이 저장 대상으로 식별
```

`SaveGame`은 `USaveGame` 파생 Class 안에서만 의미 있는 것이 아니다. Custom Save Archive에서 `ArIsSaveGame` 등을 이용해 이 Flag가 붙은 Property만 선택적으로 Serialize하는 구조에도 쓸 수 있다. 다만 이것이 `USaveGame` Object를 `SaveGameToSlot`으로 저장하는 것과 같은 개념은 아니다.

```cpp
UCLASS()
class UMySaveGame : public USaveGame
{
    GENERATED_BODY()
public:
    UPROPERTY()
    TArray<FGuid> CollectedIDs;
};
```

`UPROPERTY(SaveGame)`이 붙어 있다고 해서 `SaveGameToSlot`이 World의 모든 Actor를 자동으로 검색해서 저장해주지는 않는다. 어떤 Object를 Serialize할지, 어떤 ID로 복원할지, 어떤 Archive를 쓸지는 Save System을 직접 설계해야 한다.

기본 `SaveGameToSlot`은 전달받은 SaveGame 객체의 non-transient 속성을 기록하며 `SaveGame` 플래그로 필터링하지 않는다. 해당 플래그를 이용한 저장은 커스텀 SaveGame 아카이브와 구분한다.

### 축 5: Replication

```cpp
UPROPERTY(ReplicatedUsing=OnRep_CurrentHealth)
float CurrentHealth;
```

`Replicated`/`ReplicatedUsing`은 Network Replication Policy를 표현할 뿐이다. 실제로 동작하려면 Actor/Component Replication 활성화, `GetLifetimeReplicatedProps`의 `DOREPLIFETIME` 계열 등록, Relevancy/Connection 조건까지 Replication System 전체가 함께 맞아야 한다. "UPROPERTY(Replicated) = 네트워크 전송 자동 완결"이 아니다.

### 축 6: Specialized Metadata

```cpp
UPROPERTY(meta=(BindWidget))
TObjectPtr<UTextBlock> HealthText; // UMG Widget Tree와 C++ Member 연결

private:
UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta=(AllowPrivateAccess="true"))
float MaxHealth; // C++은 private 유지, Blueprint Read는 허용
```

`BindWidget`은 GC/Replication/SaveGame과 무관한 UMG 전용 Binding Metadata다. `AllowPrivateAccess`는 C++ Access Control과 Blueprint Exposure가 서로 다른 층위라는 것을 보여준다.

## Specifier 목적별 분류

| 목적 | 대표 Specifier |
|---|---|
| Reflection Property 등록 | `UPROPERTY()` |
| Editor 편집 | `EditAnywhere`, `EditDefaultsOnly` |
| Editor 표시(읽기 전용) | `VisibleAnywhere` |
| Blueprint 접근 | `BlueprintReadOnly`, `BlueprintReadWrite` |
| Save/Serialization 정책 | `SaveGame`, `Transient`, `Config` |
| Network | `Replicated`, `ReplicatedUsing` |
| GC Strong UObject Reference | `UPROPERTY TObjectPtr<T>` |
| UMG 연결 | `meta=(BindWidget)` |
| Private BP 접근 허용 | `meta=(AllowPrivateAccess)` |

## 언제 사용하는가

### 여러 축을 조합해서 설계하는 경우

Server 권한이 필요한 값은 Replication 축과 Blueprint 축을 함께 고려한다.

```cpp
UPROPERTY(ReplicatedUsing=OnRep_CurrentHealth, BlueprintReadOnly, Category="Health")
float CurrentHealth = 100.0f;
// Reflection 등록 + Blueprint Read만 + Server→Client 전달 + OnRep Callback, Editor Edit는 없음
```

디자이너가 조절해야 하는 값은 Editor 축과 Blueprint 축을 함께 고려한다.

```cpp
UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Health", meta=(ClampMin="1.0"))
float MaxHealth = 100.0f;
// Class Default 조절 가능 + Blueprint는 읽기만 + 최소 입력값 제한
```

### 권한을 넓게 열지 않는 경우

```cpp
UPROPERTY(EditAnywhere, BlueprintReadWrite)
float CurrentHealth; // Blueprint가 CurrentHealth = -100 같은 값을 직접 설정 가능 — State Invariant 깨짐
```

대신 읽기는 열고 변경은 함수로 제한한다.

```cpp
UPROPERTY(BlueprintReadOnly)
float CurrentHealth;

UFUNCTION(BlueprintCallable)
void ApplyDamage(float Damage); // 변경 Rule을 Function API로 강제
```

## 헷갈리기 쉬운 부분

- `UPROPERTY()`만 붙이면 Editor/Blueprint/Network/Save 기능이 전부 자동으로 켜진다고 가정하는 것 — 각 기능은 해당 축의 Specifier를 별도로 붙여야 한다.
- `TWeakObjectPtr`/`TSoftObjectPtr`도 `UPROPERTY`가 붙었으니 GC Strong Reference라고 착각하는 것 — 대상 Lifetime을 연장하지 않는다.
- `UPROPERTY(SaveGame)`을 붙이면 `SaveGameToSlot`이 자동으로 그 Actor를 찾아 저장해준다고 가정하는 것 — Save System을 직접 설계해야 한다.
- `Replicated`만 붙이면 네트워크 동기화가 끝난다고 가정하는 것 — `GetLifetimeReplicatedProps`/`DOREPLIFETIME` 등록이 빠지면 동작하지 않는다.
- 모든 값을 `EditAnywhere, BlueprintReadWrite`로 열어서 State Invariant를 깨뜨리는 것.

## 프로젝트 메모

프로젝트의 UPROPERTY를 Editor/Blueprint/Network/Save/GC 목적별로 분류하거나, `SaveGame` Flag 기반 Custom Archive를 실제로 실험해보지는 않았다. `CurrentHealth`를 `BlueprintReadWrite`에서 API 기반 변경으로 제한했을 때의 구조 비교도 아직 하지 않았다.

## 정리

`UPROPERTY`는 하나의 "노출 옵션"이 아니라 Editor Exposure, Blueprint Exposure, GC Reference Tracking, Serialization, Replication, Specialized Metadata라는 서로 다른 여섯 축을 여는 진입점이며, 필요한 축만 최소한으로 열어서 State Ownership을 지키는 것이 설계의 핵심이다.

## 관련 문서

- [Unreal Reflection System](Unreal%20Reflection%20System.md)
- [UCLASS / USTRUCT / UENUM](UCLASS%20USTRUCT%20UENUM.md)

## 참고 자료

- https://dev.epicgames.com/documentation/unreal-engine/unreal-engine-uproperties
- https://dev.epicgames.com/documentation/unreal-engine/object-pointers-in-unreal-engine
