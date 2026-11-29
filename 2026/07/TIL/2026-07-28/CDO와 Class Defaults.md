# CDO와 Class Defaults

## 연결되는 개념

`Class Reference와 Object Reference`에서 Class와 Instance를 구분했고, `C++ 클래스와 Blueprint 상속 구조`에서는 Native C++ Parent와 Blueprint Child가 서로 다른 Default를 가질 수 있다는 점을 정리했다.

변수 하나를 예로 들어 Default 값이 결정되는 경로를 정리했다.

```text
Native Constructor
        ↓
Native Class CDO Default
        ↓
Blueprint Child Default Override
        ↓
Blueprint Class CDO
        ↓
Runtime Instance 초기값
```

기존에는 생성자를:

```text
"CDO를 초기화하는 함수"
```

처럼만 이해하기 쉬웠지만, C++ Constructor는 CDO 생성뿐 아니라 UObject Instance 생성 과정에도 관여한다. CDO는 그중 **Class별 기본 Object Template**이라는 별도 개념이다.

> 참고  
> Epic Games - Gameplay Classes / Constructor Format  
> https://dev.epicgames.com/documentation/unreal-engine/gameplay-classes-in-unreal-engine  
>
> Epic Games - Objects  
> https://dev.epicgames.com/documentation/en-us/unreal-engine/objects-in-unreal-engine  
>
> Epic Games - GetDefault  
> https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/CoreUObject/GetDefault

## CDO란 무엇인가

CDO(Class Default Object)는 `UClass`마다 존재하는 **기본값을 담는 특별한 Object**다.

```text
AMyCharacter UClass
└─ AMyCharacter CDO

BP_MyCharacter Generated UClass
└─ BP_MyCharacter CDO
```

Epic 문서에서는 CDO를 앞으로 생성될 Object Instance의 기반이 되는 **master/default copy**로 설명한다.

CDO는 일반 Gameplay Instance처럼 World에서 이동하거나 Gameplay를 수행하기 위한 객체가 아니다.

```text
Runtime Actor
→ World에서 실제 동작

CDO
→ 해당 Class의 Default Template
```

로 역할을 구분한다.

## Native Constructor

예:

```cpp
AMyCharacter::AMyCharacter()
{
    MaxHealth = 100.0f;
}
```

이 Constructor는 Native Class Default를 구성하는 데 사용되며, UObject Instance가 생성될 때도 Constructor 경로에 참여한다.

따라서:

```text
Constructor는 오직 CDO에서 한 번 실행된다.
```

라고 설명하면 부정확하다.

반대로:

```text
Constructor에서 쓴 값이
모든 Runtime Instance의 최종 값이다.
```

라고 봐도 안 된다.

Blueprint Child나 Instance Override가 그 이후의 Default/Instance State를 달리 만들 수 있기 때문이다.

## 변수 하나로 Default 값 추적

다음 Native Property를 사용한다.

```cpp
UPROPERTY(
    EditDefaultsOnly,
    BlueprintReadOnly,
    Category="Stats"
)
float MaxHealth = 100.0f;
```

또는 Constructor:

```cpp
AMyCharacter::AMyCharacter()
{
    MaxHealth = 100.0f;
}
```

### 단계 1. Native Class Default

```text
AMyCharacter CDO
MaxHealth = 100
```

Native Class의 기본값은 CDO에 반영된다.

### 단계 2. Blueprint Child 생성

```text
BP_MyCharacter
Parent = AMyCharacter
```

Blueprint Child도 자신의 Generated Class와 CDO를 가진다.

부모 Native Default를 기반으로 시작할 수 있다.

```text
BP_MyCharacter CDO
MaxHealth = 100
```

### 단계 3. Blueprint Class Defaults에서 변경

Designer가:

```text
BP_MyCharacter
Class Defaults
MaxHealth = 150
```

으로 변경한다.

이제 개념적으로:

```text
AMyCharacter CDO
MaxHealth = 100

BP_MyCharacter CDO
MaxHealth = 150
```

가 된다.

### 단계 4. BP Class Runtime Spawn

```cpp
GetWorld()->SpawnActor<ACharacter>(
    BPCharacterClass
);
```

처럼 BP Class를 Spawn하면 해당 **실제 Spawn Class의 Default**를 기준으로 Instance가 초기화된다.

```text
BP_MyCharacter Runtime Instance
MaxHealth = 150
```

이것이:

```text
Native Constructor Default
→ Blueprint Default Override
→ Runtime Instance
```

의 핵심 흐름이다.

## Placed Instance Override는 또 별도다

앞의 `EditDefaultsOnly` 선언은 인스턴스 Details에서 편집할 수 없다. 아래는 같은 속성을 `EditAnywhere`로 선언한 별도 예로, Level에 배치한 Actor Instance에서:

```text
Details
MaxHealth = 180
```

처럼 Instance 값을 변경했다면:

```text
BP Class Default = 150
Placed Instance Override = 180
```

가 될 수 있다.

따라서 "`현재 이 Actor의 MaxHealth가 왜 180인가?`"를 확인할 때는:

```text
1. Native Default
2. Blueprint Class Default
3. Placed Instance Override
4. Runtime에서 변경됐는가?
```

순으로 추적한다.

## Constructor와 Blueprint Default의 관계

Native Constructor에서:

```cpp
MaxHealth = 200.0f;
```

로 바꿨는데 기존 Blueprint Child의 값이 그대로 `150`이라면 반드시 Bug라고 볼 수 없다.

Blueprint가 이미 해당 Property의 Default를 Override하고 있을 수 있기 때문이다.

즉:

```text
Native Parent Default 변경
        ↓
기존 Blueprint Override 존재?
        ├─ Yes → BP 값 유지 가능
        └─ No  → Native Default 영향
```

구조를 확인한다.

이 때문에 C++ Default를 바꾼 후:

```text
Blueprint Class Defaults
Reset to Default 여부
기존 Instance Override
```

를 함께 확인해야 한다.

## CreateDefaultSubobject와 CDO

Constructor에서:

```cpp
HealthComponent =
    CreateDefaultSubobject<UHealthComponent>(
        TEXT("HealthComponent")
    );
```

를 호출하면 Native Class Default Subobject 구조도 Class Default 구성의 일부가 된다.

이후 Runtime Instance는 그 Class가 정의한 Default Subobject 구조를 기반으로 자신의 Component Instance들을 구성한다.

따라서:

```text
CreateDefaultSubobject
= Runtime BeginPlay에서 Component Spawn
```

이 아니다.

Default Subobject 구조는 **Class Construction / Object Initialization 영역**이다.

## CDO에서 World-dependent Gameplay를 하면 위험한 이유

Constructor는 CDO를 구성하는 경로에도 사용된다.

따라서 Constructor 안에서:

```cpp
GetWorld()->GetAuthGameMode();
UGameplayStatics::GetAllActorsOfClass(...);
```

처럼 Runtime World State를 전제로 하는 작업을 두면 안 된다.

Constructor의 주된 역할:

```text
Default Property 설정
Default Subobject 구성
Class 구조 정의
```

Runtime World 의존 초기화:

```text
BeginPlay
PostInitializeComponents
다른 적절한 Lifecycle Hook
```

에서 처리한다.

## GetDefault<T>()

```cpp
const AMyCharacter* DefaultCharacter =
    GetDefault<AMyCharacter>();

const float DefaultHealth =
    DefaultCharacter->GetMaxHealth();
```

`GetDefault<T>()`는 새 Instance를 Spawn하는 함수가 아니라 해당 Class의 CDO를 조회하는 API다.

CDO는 일반적으로 읽기 전용으로 취급한다.

```text
Class 설정값 조회
→ GetDefault

Runtime Gameplay Object 필요
→ SpawnActor / NewObject
```

를 구분한다.

## Debugging 흐름

Runtime Actor의 Default가 예상과 다를 때:

```text
문제:
C++에서는 MaxHealth = 100인데
실제 Actor는 150으로 시작한다.

        ↓

1. 실제 Actor Class 확인
AMyCharacter?
BP_MyCharacter?

        ↓

2. Native CDO 확인
100

        ↓

3. BP Class Defaults 확인
150

        ↓

4. Instance Override 확인

        ↓

5. Runtime 변경 코드 확인
```

이 방식이면 Constructor만 계속 수정하는 것을 피할 수 있다.

## 정리

- CDO는 각 `UClass`의 Default 값을 보관하는 특별한 Object Template이다.
- C++ Constructor는 CDO 구성에 사용되지만 CDO만을 위한 전용 함수는 아니며 UObject Instance 생성 과정에도 관여한다.
- 실제 Default는 `Native Default → Blueprint Class Default → Instance Override → Runtime 변경`처럼 여러 층에서 결정될 수 있다.
- Blueprint Child는 자신의 Generated Class와 CDO를 가지므로 Native Parent와 다른 Default를 가질 수 있다.

## 관련 개념

- UClass
- [Class Reference](Class%20Reference와%20Object%20Reference.md)
- Native Parent / Blueprint Child
- [CreateDefaultSubobject](../../../08/TIL/2026-08-28/CreateDefaultSubobject%EC%99%80%20Native%20Component.md)
- Blueprint CDO
- Archetype

## 추가로 확인할 내용

- `GetDefault<AMyCharacter>()` 값과 BP Child CDO 값 비교
- Native Default 변경 후 기존 BP Override 유지 여부 확인
- Placed Instance Override까지 포함해 MaxHealth 값을 단계별 로그 기록
