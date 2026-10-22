# Unreal Module의 Public/Private Source 구조와 Build.cs Dependency

## 연결되는 개념

`C++ Header 참조 구조`에서는 한 Translation Unit 안에서 Full Include와 Forward Declaration을 선택하는 기준을 정리했다.

Module 경계에서는 한 단계 더 질문해야 한다.

```text
"이 Dependency의 타입이
내 Module의 Public Header에 노출되는가?"
```

이 질문이 `PublicDependencyModuleNames`와 `PrivateDependencyModuleNames`를 나누는 핵심 기준이다.

기존의:

```text
Public Dependency
= 다른 Module까지 Dependency를 전파

Private Dependency
= 내 Module에서만 사용
```

이라는 설명보다 **내 Public Interface가 무엇을 요구하는지**를 기준으로 보는 것이 더 정확하다.

> 참고  
> Epic Games - Unreal Engine Modules  
> https://dev.epicgames.com/documentation/unreal-engine/unreal-engine-modules  
>
> Epic Games - Module Properties  
> https://dev.epicgames.com/documentation/unreal-engine/module-properties-in-unreal-engine

## Module Source 구조

Epic이 권장하는 일반 Module 구조:

```text
Source/
└─ CombatSystem/
   ├─ CombatSystem.Build.cs
   ├─ Public/
   │  └─ CombatComponent.h
   └─ Private/
      ├─ CombatComponent.cpp
      └─ CombatDebugHelper.h
```

### Public

다른 Module이 Include해서 사용할 **Module의 Public API Header**를 둔다.

### Private

해당 Module 구현에만 필요한:

```text
.cpp
Internal Helper Header
Implementation Detail
```

를 둔다.

이 Public/Private는 C++의:

```cpp
public:
private:
```

Access Specifier와 관계없는 **Module Visibility**다.

## Build.cs Dependency의 핵심 기준

Epic 공식 문서:

```text
PublicDependencyModuleNames
→ Public Source/Header가 요구하는 Module

PrivateDependencyModuleNames
→ Private Code만 요구하고
   Public Include File은 의존하지 않는 Module
```

따라서 판단은 다음 순서다.

```text
다른 Module 타입을 사용한다.
        ↓
그 타입이 내 Public Header의 Compile에 필요한가?
        ↓
Yes
→ Public Dependency

No, .cpp/Private Header에서만 필요
→ Private Dependency
```

## 예제 1: Public Header에 외부 Module 타입이 노출되는 경우

`CombatSystem` Module의 Public Header가 `FGameplayTag`를 값으로 노출한다고 가정한다.

```cpp
// CombatSystem/Public/CombatRequest.h

#pragma once

#include "GameplayTagContainer.h"
#include "CombatRequest.generated.h"

USTRUCT(BlueprintType)
struct COMBATSYSTEM_API FCombatRequest
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere)
    FGameplayTag AttackTag;
};
```

`FGameplayTag`의 Complete Definition이 `CombatRequest.h` Compile에 필요하다.

그리고 다른 Module이:

```cpp
#include "CombatRequest.h"
```

를 Include할 때도 이 Header가 `GameplayTags` Module의 Public Header를 요구한다.

따라서:

```csharp
PublicDependencyModuleNames.AddRange(
    new string[]
    {
        "Core",
        "GameplayTags"
    }
);
```

처럼 `GameplayTags`를 Public Dependency로 두는 것이 자연스럽다.

핵심:

```text
CombatSystem의 Public Interface가
GameplayTags Type을 요구한다.
```

## 예제 2: 외부 타입을 Private cpp에서만 사용하는 경우

이번에는 `CombatComponent.cpp`에서 Niagara Effect만 Spawn한다고 가정한다.

Public Header:

```cpp
// CombatSystem/Public/CombatComponent.h

#pragma once

#include "Components/ActorComponent.h"
#include "CombatComponent.generated.h"

UCLASS()
class COMBATSYSTEM_API UCombatComponent
    : public UActorComponent
{
    GENERATED_BODY()

public:
    void PlayHitFeedback();
};
```

Private cpp:

```cpp
// CombatSystem/Private/CombatComponent.cpp

#include "CombatComponent.h"
#include "NiagaraFunctionLibrary.h"

void UCombatComponent::PlayHitFeedback()
{
    // Niagara API 사용
}
```

Public Header는 Niagara Type을 전혀 요구하지 않는다.

따라서:

```csharp
PrivateDependencyModuleNames.AddRange(
    new string[]
    {
        "Niagara"
    }
);
```

로 둘 수 있다.

즉:

```text
CombatSystem 구현은 Niagara에 의존하지만
CombatSystem Public API 사용자는
Niagara Header를 알 필요가 없다.
```

이다.

## 두 Module 관계로 보기

```text
GameModule
    ↓ depends on
CombatSystem
    ↓ private implementation
Niagara

CombatSystem Public API
    ↓
GameplayTags
```

`GameModule`이 `CombatSystem`의 `CombatRequest.h`를 Include할 때 Public Interface가 요구하는 `GameplayTags` Compile Environment가 필요하다.

반면 `CombatComponent.cpp` 내부 구현에만 쓰는 Niagara는 **CombatSystem 외부 API의 일부가 아니다.**

이 차이가 Public/Private Dependency 선택의 핵심이다.

## Forward Declaration으로 Public Dependency를 Private로 내릴 수 있는 경우

Public Header:

```cpp
class UNiagaraSystem;

UCLASS()
class COMBATSYSTEM_API UCombatComponent
    : public UActorComponent
{
    GENERATED_BODY()

private:
    UPROPERTY(EditDefaultsOnly)
    TObjectPtr<UNiagaraSystem> HitEffect;
};
```

Header에서 `UNiagaraSystem`의 Complete Definition이 필요하지 않고 Forward Declaration으로 충분하다면 실제 Niagara Header Include를 `.cpp`로 옮길 수 있다.

```cpp
#include "NiagaraSystem.h"
```

이때 `Niagara`를 Private Dependency로 유지할 수 있는지 검토할 수 있다.

즉 Forward Declaration은 단순 Compile Time 최적화뿐 아니라 **Module Public API가 다른 Module에 노출하는 Dependency를 줄이는 도구**가 될 수 있다.

## Public Header Folder와 Public Dependency는 같은 개념이 아니다

둘은 서로 연결되지만 역할이 다르다.

```text
Public/Private Source Folder
→ 내 Module의 어떤 Header를 외부에 공개하는가?

Public/Private Dependency
→ 내가 의존하는 다른 Module이
  내 Public Compile Interface에 필요한가?
```

예:

```text
CombatSystem/Public/CombatComponent.h
```

에 있는 Header라고 해서 그 Header에서 사용하는 모든 Module이 자동 Public Dependency가 되는 것은 아니다.

Forward Declaration만 하고 Complete Type 사용을 `.cpp`로 미룬다면 Private Dependency가 가능할 수 있다.

## Private Dependency를 선호하는 이유

Epic Module 문서는 가능하면 Private Dependency를 선호하면 Compile Time을 줄이는 데 도움이 될 수 있다고 설명한다.

이유:

```text
Public Dependency 증가
        ↓
Module Public Compile Environment 증가
        ↓
의존 Module이 알아야 할 Header/Dependency 범위 증가
```

따라서 "`편하니까 전부 PublicDependency`"로 넣는 것은 Module Boundary를 약하게 만든다.

하지만 반대로 필요한 Public Dependency를 억지로 Private로 두면 다른 Module이 Public Header를 Include할 때 Compile 문제가 발생한다.

최적화보다 **정확한 Public Interface 표현**이 우선이다.

## Include Path와 Dependency를 혼동하지 않는다

Build.cs에는:

```text
PublicDependencyModuleNames
PrivateDependencyModuleNames
PublicIncludePathModuleNames
PrivateIncludePathModuleNames
```

등 서로 다른 속성이 있다.

Epic Module Properties 문서에서 `*IncludePathModuleNames`는 Header 접근은 필요하지만 Module을 Import/Link Dependency로 요구하지 않는 경우를 위한 별도 개념이다.

따라서:

```text
Header를 Include할 수 있게 하고 싶다
→ 무조건 DependencyModuleNames
```

라고 단정하지 않는다.

다만 일반 Gameplay Module에서 다른 Unreal Module의 실제 Class/Function을 사용한다면 보통 DependencyModuleNames가 핵심 판단 대상이다.

## 판단 체크리스트

새 Module Dependency를 추가할 때:

```text
1. 이 Module의 Type을 어디에서 사용하는가?
        ↓
Public Header?
        → PublicDependency 후보

Private Header / cpp?
        → PrivateDependency 후보

2. Public Header에서 Forward Declaration으로 줄일 수 있는가?
        ↓
Yes
→ Include를 cpp로 이동
→ Private Dependency 가능성 재검토

3. 다른 Module이 내 Public Header를 Include할 때
   그 Dependency가 없으면 Compile 가능한가?
        ↓
No
→ Public Dependency
```

## 정리

- `PublicDependencyModuleNames` 판단 기준은 "`의존성이 전파되는가`"라는 추상 표현보다 **그 Module의 타입이 내 Public Header Compile Interface에 필요한가**다.
- Public Header가 외부 Module의 Complete Type을 요구하면 해당 Module은 Public Dependency 후보다.
- `.cpp`/Private Header 내부에서만 사용하면 Private Dependency가 적합하다.
- Forward Declaration을 활용하면 Public Header의 외부 Include를 줄이고 일부 Dependency를 Private로 유지할 수 있다.

## 관련 개념

- Include / Forward Declaration
- Complete Type
- [Unreal Module System](Unreal%20Module%20System.md)
- _API Macro
- Compile Environment
- Module Boundary

## 추가로 확인할 내용

- 현재 Build.cs Dependency를 Public Header 노출 기준으로 다시 분류
- Public Header의 불필요한 Engine Module Include 제거
- Forward Declaration 후 Public → Private로 내릴 수 있는 Dependency 확인
