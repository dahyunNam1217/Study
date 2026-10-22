# GENERATED_BODY와 .generated.h

## 궁금했던 점

"GENERATED_BODY() 한 줄이 .generated.h 파일 하나의 코드 전체를 그대로 붙여넣는다"고 단순화했다가, 실제 Generated Artifact가 `.generated.h` 하나로 끝나지 않는다는 것과, IntelliSense 빨간 줄이 실제 Build 실패와 다른 문제라는 것을 확인하며 정리했다.

## 개념과 동작 방식

UHT는 `UCLASS`/`USTRUCT`/`UENUM`/`UINTERFACE`/`UPROPERTY`/`UFUNCTION` 같은 reflected declaration을 분석해서, Engine Object System이 사용할 추가 C++ 코드를 생성한다. 이 Generated Artifact는 `.generated.h` 하나만이 아니라 Module 단위의 generated C++ source(`.gen.cpp` 계열)까지 포함한다.

```text
MyObject.h
→ UHT
→ Intermediate Generated Code
   ├─ MyObject.generated.h
   └─ Module 단위 generated C++ source
```

`GENERATED_BODY()`는 이 Generated Boilerplate와 현재 Class/Struct 선언을 연결하는 매크로다. "이 한 줄이 특정 파일의 특정 코드 전체를 그대로 붙인다"고 기계적으로 이해하기보다, "UHT Generated Header/Source와 Engine Macro가 함께 Class Registration, Reflection, Generated Function 연결에 필요한 코드를 구성한다"고 이해하는 편이 정확하다.

빌드 파이프라인 상 UHT와 C++ Compiler는 서로 다른 도구다.

```text
UBT → (필요 시) UHT: Reflection Header 분석, Generated Code 생성 → C++ Compiler: 원본+Generated 코드 Compile → Linker
```

그래서 "잘못된 UPROPERTY/UFUNCTION 선언"은 UHT 단계에서 실패할 수 있고, "일반 C++ Syntax/Type Error"는 Compiler 단계에서 실패한다 — 같은 "빌드 오류"로 뭉뚱그리면 안 된다.

## 코드 예시

```cpp
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MyActor.generated.h" // 이 Header의 마지막 include여야 함

// 이 아래에 다른 #include를 두지 않음
```

필요한 다른 Header는 `.generated.h` 위에 Include하거나 Forward Declaration을 사용한다. 이 규칙은 Unreal Header Parsing과 Generated Declaration 구조를 일관되게 유지하기 위한 Format Rule이다.

## 언제 사용하는가

### IntelliSense 빨간 줄 vs 실제 Build 실패
Visual Studio IntelliSense는 UHT Build Pipeline 자체가 아니다. IDE Parser가 `GENERATED_BODY()`, `.generated.h`, UFUNCTION-generated declaration을 완전히 해석하지 못하거나 Project Metadata가 오래되면 빨간 줄이 뜰 수 있지만, 이는 실제 UHT/Compiler Error와 다르다.

```text
1. 실제 Build 실행
2. UHT / Compiler Log 확인
3. Build 성공 && IntelliSense만 Error → IDE Metadata 문제로 분리
```

### Generated 상태가 의심될 때
`.generated.h`를 직접 열어 고치지 않는다. 대신:

```text
Reflection 선언 확인 → .generated.h Include 위치 확인 → 실제 Build Log 확인
→ 필요 시 Editor 종료 → Intermediate Generated Artifact 재생성 → Project/IDE Metadata 재생성
```

Generated File은 원본이 아니라 Source로부터 다시 만들어지는 Build Artifact이므로, 직접 수정해도 다음 UHT 실행에서 사라진다.

## 헷갈리기 쉬운 부분

- `StaticClass()` 등 특정 함수의 구현이 반드시 `.generated.h` 한 파일 안에 있다고 단정하는 것 — Generated Code의 정확한 파일 배치는 Engine Version/Build Configuration에 따라 달라질 수 있다.
- `.generated.h` 아래에 다른 Header를 Include해서 Parsing 순서를 깨뜨리는 것.
- Generated Code Error를 보고 Generated File 자체를 고치는 것 — 그 코드를 만들어낸 원본 `UCLASS`/`UPROPERTY`/`UFUNCTION` 선언을 고쳐야 한다.
- IntelliSense 빨간 줄만 보고 코드에 실제 문제가 있다고 단정하는 것.

## 프로젝트 메모

Intermediate 폴더에서 `.generated.h`/`.gen.cpp` 실제 위치, IntelliSense Error와 Build Result가 달랐던 구체적 사례는 아직 기록하지 않았다.

## 정리

`.generated.h`는 UHT가 만드는 Generated Artifact의 한 부분일 뿐이며, `GENERATED_BODY()`는 그 Boilerplate와 선언을 연결하는 매크로다. UHT Error와 Compiler Error, 그리고 IntelliSense 진단과 실제 Build 결과는 각각 서로 다른 층위이므로 분리해서 판단해야 한다.

## 관련 문서

- [Unreal Reflection System](Unreal%20Reflection%20System.md)
- [UCLASS / USTRUCT / UENUM](UCLASS%20USTRUCT%20UENUM.md)

## 참고 자료

- https://dev.epicgames.com/documentation/unreal-engine/unreal-header-tool-for-unreal-engine
