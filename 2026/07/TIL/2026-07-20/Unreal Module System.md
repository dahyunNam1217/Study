# Unreal Module System

## 공부하게 된 이유

처음에는 `Type = ModuleType.Runtime`을 `Build.cs` 설정처럼 적었다. 찾아보니 Module 관련 정보는 두 파일에 나뉘어 있었다. `.Build.cs`는 "어떻게 컴파일하는가", `.uproject`·`.uplugin`은 "어디서 언제 로드하는가"를 정한다.

## Module이란

관련 C++ 코드를 하나의 빌드·의존성 경계로 묶는 단위다. `Core`, `CoreUObject`, `Engine`, `GameplayTags`, `Niagara`, 그리고 내 게임 Module이 모두 Module이다. Module을 나누는 이유는 의존성 경계, Public API 경계, 컴파일 환경, Runtime/Editor 코드, 로딩 정책을 분리하기 위해서다.

```text
Source/
└─ MyGame/
   ├─ MyGame.Build.cs
   ├─ Public/    다른 Module이 Include할 헤더
   └─ Private/   구현과 내부 헤더
```

## Build.cs: 어떻게 컴파일하는가

```csharp
public class MyGame : ModuleRules
{
    public MyGame(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine" });
        PrivateDependencyModuleNames.AddRange(new string[] { "Niagara" });
    }
}
```

의존 Module, Include·컴파일 환경, PCH 정책, 전처리 정의, 플랫폼별 규칙을 정한다. Public과 Private 의존성 구분은 [Public/Private Source와 Build.cs Dependency](Unreal%20Module의%20Public%20Private%20Source%20구조와%20Build.cs%20Dependency.md)에 정리했다.

## Module Descriptor: 어디서, 언제 로드하는가

```json
"Modules": [
    { "Name": "MyGame", "Type": "Runtime", "LoadingPhase": "Default" },
    { "Name": "MyGameEditor", "Type": "Editor", "LoadingPhase": "Default" }
]
```

| 항목 | 의미 |
|---|---|
| `Type` | 어떤 실행 환경에서 로드할 수 있는가. `Runtime`은 게임 빌드에 포함, `Editor`는 에디터에서만 |
| `LoadingPhase` | 시작 과정의 어느 시점에 로드하는가. 대부분 `Default`, 특수한 경우 `PreDefault`, `PostEngineInit` 등 |

게임 Runtime Module이 에디터 전용 API를 직접 쓰면 Shipping 빌드에서 문제가 생긴다. 커스텀 Detail Panel이나 에셋 검증 도구는 별도 Editor Module로 분리한다.

## 의존 방향

```text
Game → Combat → CoreGameplay
```

두 Module이 서로를 직접 의존하면 빌드와 설계 모두 문제가 된다. 근본 원인은 두 Module의 Public API가 서로의 구현을 동시에 요구한다는 결합이다. 공통 하위 Module이나 Interface Module을 두거나, 의존 방향을 다시 설계하거나, Delegate로 경계를 끊는다.

## Module과 바이너리는 다르다

Module은 논리적 경계다. Modular 빌드에서는 Module마다 DLL이 생기지만, Monolithic 빌드에서는 여러 Module이 실행 파일 하나로 링크된다. 바이너리 배치와 상관없이 의존성·컴파일 규칙·API 경계는 유지된다.

## 비교

| 질문 | 파일 |
|---|---|
| 어떤 Module에 의존하는가, Public인가 Private인가 | `.Build.cs` |
| 컴파일러·PCH 규칙은 무엇인가 | `.Build.cs` |
| Runtime인가 Editor인가 | `.uproject` / `.uplugin` |
| 언제 로드되는가 | `.uproject` / `.uplugin`의 `LoadingPhase` |

## 정리

- Module은 컴파일·의존성·API·로딩의 논리적 경계다.
- `.Build.cs`는 의존성과 컴파일 규칙, `.uproject`·`.uplugin`은 Module 종류와 로딩 시점을 정한다.

## 참고 자료

- [Epic Games - Unreal Engine Modules](https://dev.epicgames.com/documentation/unreal-engine/unreal-engine-modules)
- [Epic Games - Module Properties](https://dev.epicgames.com/documentation/unreal-engine/module-properties-in-unreal-engine)
- [Epic Games - Plugins](https://dev.epicgames.com/documentation/unreal-engine/plugins-in-unreal-engine)
