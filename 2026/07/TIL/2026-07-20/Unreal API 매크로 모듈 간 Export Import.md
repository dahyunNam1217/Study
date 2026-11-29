# Unreal API 매크로: 모듈 간 Export / Import

## 궁금했던 점

"Build.cs에 Dependency를 선언했다"와 "다른 Module에서 그 Symbol을 실제로 Link할 수 있다"가 같은 문제라고 착각했다가, `MODULENAME_API`가 Module Boundary를 넘는 Symbol Visibility를 별도로 담당한다는 것을 확인했다.

## 개념과 동작 방식

```cpp
UCLASS()
class DONTMELT_API ADMPlayerCharacter : public ACharacter
{
    GENERATED_BODY()
};
```

`DONTMELT_API`는 Build Configuration에 따라 Symbol Export/Import 의미를 제공한다. 핵심 질문은 "이 Class/Function을 다른 Module의 Native C++ Code에서 직접 참조해야 하는가"이다.

"Module 하나 = DLL 하나"는 절대 규칙이 아니다. Windows의 DLL 기반 Modular Build에서는 API Macro가 `__declspec(dllexport)`/`__declspec(dllimport)` 역할을 하지만, Monolithic Build에서는 모든 Code가 하나의 실행 파일로 합쳐지며 API Macro가 Empty가 될 수 있다. 다른 플랫폼에서는 각 플랫폼과 빌드 방식의 심볼 가시성 규칙이 적용된다. Module은 Compile/Dependency/Load의 논리적 경계이고, Binary 배치는 Platform/Build Configuration에 따라 달라진다.

Build.cs Dependency와 `_API` Macro는 다른 역할이다.

```csharp
PrivateDependencyModuleNames.Add("CombatSystem"); // Compile/Link Environment 필요
```

```cpp
class COMBATSYSTEM_API UCombatComponent : public UActorComponent { }; // Symbol Visibility 제공
```

Dependency와 Symbol Visibility 둘이 함께 맞아야 Cross-module Native Access가 성립한다.

## 코드 예시

```cpp
// Module 내부 구현: Export 불필요
class FCombatInternalCache { };

// 다른 Module에서 Native Function을 직접 호출: API 필요
class COMBATSYSTEM_API UCombatService { };

// MinimalAPI: Type Information만 제한적으로 Export (Full Export 아님)
UCLASS(MinimalAPI)
class UMyObject : public UObject { GENERATED_BODY() };
```

## 언제 사용하는가

### _API가 필요한 경우
Public Header에 있고, 외부 Module에서 이 Symbol을 직접 Link해야 할 때. "Public 폴더에 있나"만으로 결정하지 않고 "외부 Module의 Native Code가 이 Symbol을 직접 Link해야 하는가"로 판단한다.

### MinimalAPI를 쓰는 경우
다른 Module에서 Type Cast/Type Information 정도만 필요하고, Non-inline Member Function을 자유롭게 호출할 Full Export까지는 필요 없을 때. 목적은 불필요한 Native Symbol Export 범위를 줄이는 것이다.

### 함수 단위로 Export 범위를 좁히는 경우
Class 전체를 Full Export하지 않고 특정 함수만 외부에서 필요하다면, 그 함수에만 API Macro를 명시하는 구조를 검토할 수 있다(실제 적용 시 Link 결과를 검증해야 한다).

## 헷갈리기 쉬운 부분

- `LNK2001`/`unresolved external symbol`이 뜨면 무조건 `_API` 누락으로 단정하는 것 — Definition 누락, Signature 불일치, Dependency 누락 등 원인이 다양하다.
- Reflection에 등록(`UCLASS`/`UFUNCTION`)되어 있으니 다른 Module에서 Native Link도 자동으로 가능하다고 착각하는 것 — Reflection Exposure(Metadata)와 Module API(Native Link Symbol Visibility)는 별개다.
- 모든 Class에 습관적으로 `_API`를 붙이는 것 — Module 내부에서만 쓰는 구현 Class는 Export가 필요 없다.

## Reflection Visibility와 다른 축이라는 것

`UCLASS`, `UFUNCTION`이 Reflection에 등록된다고 해서 다른 Module의 C++ Code가 해당 Non-exported Native Function을 직접 Link할 수 있다는 뜻은 아니다.

```text
Reflection Exposure → Unreal Type/Function Metadata
Module API          → Native Link Symbol Visibility
```

이 둘을 같은 것으로 묶으면, "Reflection에 등록했으니 다른 Module에서도 당연히 호출된다"는 잘못된 가정으로 이어지기 쉽다.

## 정리

`MODULENAME_API`의 핵심은 Module Boundary를 넘는 Native Symbol Visibility이며, Build.cs Dependency(컴파일/의존 관계)와는 다른 축이다. Monolithic Build에서는 API Macro가 비어있을 수 있으므로 "Module = DLL"이라는 가정은 하지 않는다.

## 관련 문서

- [Unreal Module의 Public/Private Source 구조와 Build.cs Dependency](Unreal%20Module의%20Public%20Private%20Source%20구조와%20Build.cs%20Dependency.md)

## 참고 자료

- https://dev.epicgames.com/documentation/unreal-engine/module-api-specifiers-in-unreal-engine
