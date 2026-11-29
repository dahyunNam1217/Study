# C++ 컴파일 오류를 읽는 방법

## 궁금했던 점

빌드 로그에 수십 개의 Error가 한꺼번에 뜰 때, "Exit Code 6" 같은 최종 결과만 보고 원인을 못 찾는 문제를 반복해서, 오류를 단계별로 분리해서 읽는 방법을 정리했다.

## 개념과 동작 방식

Unreal C++ 빌드는 서로 다른 도구가 순서대로 관여한다. 각 단계는 실패하는 이유와 확인 방법이 다르다.

```text
UHT (Reflection Macro 처리)
→ C++ Compiler (Compile-time)
→ Linker (Link-time)
→ Runtime
```

**Compile-time Error**는 Compiler가 Translation Unit을 기계어로 바꾸는 단계에서 발생한다. Syntax(세미콜론 누락 등), Type 불일치, Declaration을 찾지 못하는 Name 오류, `override` Signature 불일치가 여기 속한다.

**Link-time Error**는 각 Translation Unit이 컴파일된 뒤 최종 실행 파일/모듈로 연결하는 단계에서 발생한다. Compile 단계에서는 Declaration만 있으면 통과하지만, 실제 Definition을 Linker가 찾지 못하면 실패한다. `LNK2001`, `LNK2019`가 대표적이다.

**Runtime Error**는 Compile/Link가 모두 성공한 뒤, 실행 중에 나타난다(Access Violation, check/assert 실패, 잘못된 Index 접근 등). 이 단계에서는 Compiler 메시지가 아니라 Call Stack·Crash Log·UE_LOG·Debugger가 근거가 된다.

**Undefined Behavior(UB)**는 이 세 범주 중 어디에도 속하지 않는다.

```cpp
int Arr[3] = {1, 2, 3};
int Value = Arr[5]; // 범위 밖 접근을 보여 주는 예시. 실행하지 않는다.
```

"실행됐다"가 "정의된 올바른 C++ 동작이다"를 의미하지는 않는다. Dangling Pointer 역참조, Lifetime이 끝난 객체 접근, Signed Integer Overflow 등이 UB로 이어질 수 있으며, Crash할 수도, 우연히 동작할 수도, 최적화 옵션에 따라 다른 결과가 나올 수도 있다.

## 코드 예시

```cpp
// Compile-time: override Signature 불일치
void BegnPlay() override; // Base에 대응하는 virtual이 없어 오류

// Link-time: 선언만 있고 정의가 없음
void Attack(); // Header
Attack();      // 호출은 컴파일되지만, 정의가 없으면 Link 단계에서 실패

// Undefined Behavior: 빌드에 성공하더라도 동작이 정의되지 않음
int* Ptr = nullptr;
*Ptr = 10;
```

## 언제 사용하는가

### UBT(Unreal Build Tool)로 좁혀야 하는 경우
UBT는 Module/Target Rule 확인, Dependency 구성, UHT 실행 여부 판단, Compiler/Linker 실행을 조율(Orchestration)하는 상위 도구다. UBT 자체를 C++ Compiler와 동일시하면 안 되며, `MSB3073`/Exit Code처럼 UBT가 보고하는 메시지는 하위 Build Command 실패를 요약한 Wrapper Error일 수 있다.

### UHT(Unreal Header Tool)로 좁혀야 하는 경우
`UCLASS()`, `USTRUCT()`, `UPROPERTY()`, `UFUNCTION()`, `GENERATED_BODY()` 같은 Reflection Macro 규칙을 위반하면, C++ Compiler에 도달하기 전에 UHT 단계에서 먼저 실패할 수 있다.

### Compiler로 좁혀야 하는 경우
현재 Translation Unit만 보고 "C++ 코드 자체를 올바르게 해석/생성할 수 있는가"가 문제라면 Compiler 단계다. Syntax, Type, override Signature 불일치가 대표적이다.

### Linker로 좁혀야 하는 경우
"Compiler는 호출을 이해했는데 최종 Symbol을 연결하지 못했는가"가 판단 질문이다. 대표 원인은 선언만 있고 정의가 없는 경우, Header/CPP Signature 불일치(특히 `const` 누락), Namespace/Class Scope 불일치, 빌드 대상에 필요한 Object/Library가 빠진 경우다.

### Runtime으로 좁혀야 하는 경우
Compile과 Link가 모두 성공했는데 실행 중 이상 동작이나 Crash가 난다면, Compiler 메시지가 아니라 Call Stack, Crash Log, `UE_LOG`, Debugger Breakpoint, Object 상태를 근거로 확인해야 한다. 이 단계는 "무엇을 컴파일했는가"가 아니라 "지금 이 실행에서 무슨 일이 벌어졌는가"를 보는 것이므로 접근 방식 자체가 다르다.

### Error Code로 단계를 분류하는 경우

| Error Code | 의미 |
|---|---|
| C1083 | Compiler가 Include File을 열지 못함 |
| C3668 | override 대상 Signature 불일치 |
| C4458 | Name Hiding 경고/오류 |
| LNK2001 | Linker가 Symbol Definition을 찾지 못함 |
| MSB3073 / Exit Code | 하위 Build Command 실패를 상위에서 보고한 결과일 수 있음 |

Error Code를 외우는 목적은 정답 암기가 아니라 "이 오류가 어느 단계의 문제인가"를 빠르게 좁히는 것이다.

## 실전 탐색 순서

```text
Build 실패
→ 1. UHT / Compiler / Linker / Build Wrapper 중 어디인가?
→ 2. 최초 Actionable Error Code와 파일/라인 확인
→ 3. 최근 변경 파일 확인
→ 4. Error 종류에 맞는 후보만 만든다
→ 5. 한 후보씩 검증
→ 6. 다시 Build
→ 7. 연쇄 Error가 함께 사라졌는지 확인
```

예를 들어 Link Error인데 Include Path를 계속 수정하는 것은 단계 분류가 먼저 되지 않았기 때문에 생기는 비효율이다. 반대로 UHT Error(예: `GENERATED_BODY()` 누락)를 두고 Compiler 옵션을 의심하는 것도 같은 종류의 시간 낭비다.

## 헷갈리기 쉬운 부분

- Error 개수를 문제 개수로 착각하는 것 — 세미콜론 누락 한 줄이 Parser 상태를 깨뜨려 여러 연쇄 Error를 만들 수 있다.
- "출력의 첫 줄이 항상 Root Cause"라고 단정하는 것 — 병렬 Compile Job으로 로그 순서가 섞이거나, UBT/MSBuild 메시지가 먼저/나중에 보일 수 있다. 첫 번째로 구체적인 파일/라인/에러 코드가 있는 Actionable Error를 찾는 것이 더 안전하다.
- UB를 "Compile Error의 한 종류"로 취급하는 것 — UB는 표준이 동작을 규정하지 않는 경우다. 빌드 성공이나 런타임 증상이 보장되지 않는다.
- 여러 Error 메시지를 하나씩 순서대로 다 고치려는 것 — 최초의 구체적인 Error 하나를 먼저 해결하고 재빌드해서 나머지가 연쇄 Error였는지 확인하는 편이 빠르다.

## Undefined Behavior를 별도 범주로 다뤄야 하는 이유

UB는 "Compile Error가 아니다"라는 점만 기억해도 절반은 해결된다. 나머지 절반은 UB가 항상 눈에 띄는 실패로 나타나지 않는다는 것이다. 같은 코드가 어떤 빌드 설정에서는 Crash 없이 동작하는 것처럼 보이다가, Optimization 옵션을 바꾸거나 다른 머신에서 실행하면 다른 결과가 나올 수 있다. 따라서 "지금 문제없이 실행됐다"는 사실을 "이 코드가 올바르다"는 근거로 쓰면 안 된다.

## 정리

Build 실패는 UHT → Compiler → Linker → Runtime 중 어느 단계인지부터 구분해야 하며, 여러 Error가 함께 뜨면 최초의 Actionable Error에서 Root Cause 하나를 좁혀 수정한 뒤 재빌드로 연쇄 Error가 함께 사라지는지 확인한다.

## 관련 문서

- [함수의 선언 · 정의 · 호출](../2026-07-13/함수의%20선언%20·%20정의%20·%20호출.md)

## 참고 자료

- https://dev.epicgames.com/documentation/en-us/unreal-engine/build-configuration-for-unreal-engine
