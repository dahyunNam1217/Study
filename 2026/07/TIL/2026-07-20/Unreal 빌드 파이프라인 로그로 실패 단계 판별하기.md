# Unreal 빌드 파이프라인: 로그로 실패 단계 판별하기

## 연결되는 개념

기존에는 Build 과정을 다음과 같이 외우기 쉬웠다.

```text
UBT
→ UHT
→ Compiler
→ Linker
```

이 그림은 큰 흐름을 이해하는 데는 유용하지만 **네 개의 독립 프로그램이 항상 정확히 한 번씩 직렬로 실행되는 고정 파이프라인**처럼 받아들이면 부정확하다.

더 정확한 관점은:

```text
UBT
= Build Orchestrator

필요한 경우
→ UHT Code Generation

그 결과와 일반 C++ Source
→ Compiler Action들

필요한 Object/Binary
→ Link Action
```

이다.

또 여러 Compile Action은 병렬로 실행될 수 있어 Build Log의 출력 순서와 원인 순서가 항상 동일하지 않을 수 있다.

> 참고  
> Epic Games - Unreal Build Tool  
> https://dev.epicgames.com/documentation/en-us/unreal-engine/unreal-build-tool-in-unreal-engine  
>
> Epic Games - Unreal Header Tool  
> https://dev.epicgames.com/documentation/unreal-engine/unreal-header-tool-for-unreal-engine

## UBT는 Build 전체를 조율한다

Unreal Build Tool은 다음 정보를 읽어 Build 환경과 Action Graph를 구성한다.

```text
Target.cs
Build.cs
Module Dependency
Platform
Configuration
Source 변경 상태
```

그 뒤 필요한 Tool/Action을 실행한다.

따라서 UBT를:

```text
Compiler 앞에서 Build.cs만 읽는 1단계 프로그램
```

정도로 축소하지 않는다.

UBT 자체가 전체 Unreal C++ Build Process를 관리하는 Orchestrator다.

## UHT는 UObject Code Generation 담당

Epic 공식 UHT 문서에서는 Unreal의 Code Compilation을 크게:

```text
1. UBT가 UHT 실행
   → Unreal Metadata Header Parsing
   → Generated Code 생성

2. UBT가 C++ Compiler 실행
   → 결과 Compile
```

로 설명한다.

UHT가 처리하는 대표 Macro:

```text
UCLASS
USTRUCT
UENUM
UPROPERTY
UFUNCTION
GENERATED_BODY
```

따라서 Reflection 선언 자체가 잘못되면 MSVC Compile Error가 나오기 전에 UHT가 Build를 중단할 수 있다.

## Compiler 단계

Compiler는 Translation Unit을 Compile한다.

여기에는:

```text
일반 Header
.generated.h
.cpp
```

가 함께 포함될 수 있다.

대표 Error:

```text
C1083
→ Include File을 열 수 없음

C3668
→ override로 선언했지만 Base virtual Function과 일치하지 않음

C4458
→ Name Hiding 관련 진단
```

이 Error들은 "`UHT가 실패했다`"와 다른 종류다.

### C1083 예시

```text
fatal error C1083:
Cannot open include file
```

우선 확인:

```text
Header 실제 위치
#include 경로
Module Public/Private 경계
Build.cs Dependency
```

### C3668 예시

```text
method with override specifier 'override'
did not override any base class methods
```

우선 확인:

```text
함수 이름
Parameter Type
const
_Implementation 규칙
Base Signature
```

## Linker 단계

Compiler가 각 Translation Unit을 성공적으로 Object Code로 만들었어도 최종 Symbol 연결에 실패할 수 있다.

대표:

```text
LNK2001
LNK2019
unresolved external symbol
```

후보:

```text
Declaration만 있고 Definition 없음
Header / cpp Signature 불일치
필요 Library/Module Link Dependency 누락
Export Symbol 문제
```

따라서 Link Error가 나왔는데 Syntax/Include만 계속 수정하는 것은 실패 단계를 먼저 분류하지 못한 것이다.

## Build Wrapper / Environment Error

Visual Studio의 MSBuild는 Unreal Build Command를 실행하고 그 결과를 상위 단계에서 보고할 수 있다.

예:

```text
MSB3073
command exited with code 6
```

여기서:

```text
Code 6
= Root Cause
```

라고 보면 안 된다.

이 메시지는 **아래에서 실행된 Unreal Build Command가 실패했다는 상위 결과**일 수 있다.

그보다 앞쪽에서:

```text
C1083
LNK2001
DLL 사용 중
Conflicting UBT Instance
UHT Error
```

같은 최초의 Actionable Error를 찾아야 한다.

## 오류 단계 판별표

| 로그 / Error | 우선 분류 | 먼저 확인 |
|---|---|---|
| UHT로 확인된 파싱·생성 오류 | UHT | Reflection Macro, `.generated.h`, UFUNCTION/UPROPERTY 선언 |
| `C1083` | Compiler / 파일 열기 실패 | 진단의 파일 종류와 경로, 검색 경로 및 의존성 |
| `C3668` | Compiler | Base Signature, `override`, `_Implementation` |
| `C4458` | Compiler Diagnostic | Name Hiding |
| `LNK2001` | Linker | Definition, Signature, Module/Export |
| `LNK2019` | Linker | Missing Symbol Definition/Library |
| `A conflicting instance of UnrealBuildTool...` | Build Orchestration / Process | 중복 UBT Process |
| DLL/PDB 접근 실패 | Build Environment | Editor/Live Coding가 File 사용 중인지 |
| `MSB3073 / Exit Code 6` | Wrapper Result | **앞선 실제 Error부터 확인** |

이 표의 목적은 Error Code를 암기하는 것이 아니라 **어느 종류의 원인 후보부터 볼지 제한하는 것**이다.

`.generated.h`가 진단에 나오는 것만으로 UHT 실패라고 판단할 수 없다. 최초 실패 액션과 도구 접두사로 UHT의 생성 실패와 C++ 컴파일 단계의 include 실패를 구분한다.

## "첫 Error"도 기계적으로 한 줄만 보면 안 된다

Unreal Build는 여러 Compile Action을 병렬로 처리할 수 있다.

따라서 Build Output에서 시간상 위에 보이는 첫 문장이 항상 실제 Root Cause라고 보장할 수 없다.

더 좋은 기준:

```text
1. 마지막 MSB/Exit Code는 일단 보류
2. 위쪽으로 올라가 구체적인 Error Code 탐색
3. 파일/라인/Tool이 명시된 Actionable Error 확인
4. 같은 Root Cause에서 파생된 Error인지 묶어서 판단
```

이다.

예:

```text
generated header parse 실패
        ↓
관련 Type를 찾지 못하는 Error 여러 개
        ↓
마지막 MSB3073
```

일 수 있다.

## 오류를 확인할 순서

```text
Build 실패
        ↓
[1] 어느 Tool이 Error를 냈는가?
UBT / UHT / Compiler / Linker / MSBuild
        ↓
[2] Error Code / File / Line이 있는가?
        ↓
[3] 해당 단계에 맞는 원인 후보만 만든다.
        ↓
[4] 최근 변경과 교차 확인
        ↓
[5] 최소 수정
        ↓
[6] 다시 Build
        ↓
[7] 연쇄 Error가 같이 사라졌는지 확인
```

이 방식이면 Build Error를 무작정:

```text
Intermediate 삭제
Generate Project Files
Editor 재설치
```

부터 시도하는 것을 줄일 수 있다.

## 기존 오류 경험과 연결

이 문서는 각 Error Incident 자체를 대신하지 않는다.

별도 Debugging TIL에서:

```text
C1083
C3668
C4458
LNK2001
Live Coding DLL Lock
UBT 중복 실행
MSB3073 / Exit Code 6
```

를 각각 실제 로그와 함께 기록하고, 이 문서에서는 그 Error가 **Build Pipeline 어디에 속하는지 찾는 Index 역할**을 한다.

실제 로그가 없는 Error는 Incident처럼 재구성하지 않는다.

## 정리

- UBT는 단순 첫 단계가 아니라 Unreal C++ Build를 조율하는 Orchestrator다.
- 필요한 Reflection Code Generation이 있으면 UBT가 UHT를 실행하고 이후 Compiler Action을 구성한다.
- Compiler와 Linker Error는 서로 다른 실패 단계이며 원인 후보도 다르다.
- MSB3073/Exit Code 6 같은 상위 결과보다 앞선 구체적인 Tool Error를 먼저 찾는다.

## 관련 개념

- Translation Unit
- [Unreal Module](Unreal%20Module%20System.md)
- Reflection / UHT
- C1083
- C3668
- LNK2001
- Exit Code 6

## 추가로 확인할 내용

- 실제 Build Log에서 Tool 이름별로 Error 분류
- C1083/C3668/LNK2001 Incident 문서와 상호 링크
- Exit Code 6 이전의 최초 Actionable Error 찾기 연습
