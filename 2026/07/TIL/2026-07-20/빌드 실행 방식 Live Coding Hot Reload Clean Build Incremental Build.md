# 빌드 실행 방식: Live Coding / Hot Reload / Clean Build / Incremental Build

## 궁금했던 점

"일반 Build는 항상 전체를 다시 컴파일하고, Live Coding은 함수 Body만 가능하다"고 단순화했다가, 실제로는 UBT가 변경 범위를 계산해서 필요한 것만 다시 빌드하고 Live Coding도 Object Reinstancing으로 일부 구조 변경까지 처리한다는 것을 확인했다.

## 개념과 동작 방식

- **Incremental Build**: 변경된 Source와 그 영향을 받는 Dependency만 다시 컴파일한다. "Visual Studio Build = 매번 전체 재컴파일"이 아니라, 평소 개발의 기본 반복 방식이다.
- **Clean Build**: 기존 Build Output을 제거하고 처음부터 다시 빌드한다. "항상 정확한 방법"이 아니라, 기존 Intermediate/Binary 상태가 문제에 영향을 주는지 배제하기 위한 진단 수단이다.
- **Live Coding**: Editor를 실행한 채로 C++ 변경을 다시 컴파일·Patch한다. 함수 Body 변경뿐 아니라, Object Reinstancing을 통해 `UCLASS`/`UFUNCTION`/`USTRUCT`/`UENUM`/`UDELEGATE` 등 Reflection 구조 변경도 일정 범위 처리할 수 있다. "Reflection 변경은 Live Coding으로 절대 불가능"이라고 단정하면 안 된다.
- **Hot Reload**: Live Coding을 비활성화했을 때 Editor가 사용하는 대안 Reload 방식. 목적은 같지만(Editor 종료 없이 Native Code 반영) 내부 방식은 다르다.

## 코드 예시

```cpp
// 함수 Body 변경: Live Coding으로 즉시 반복 검증하기 좋음
void AMyCharacter::TakeDamageEffect()
{
    PlayHitEffect();
}
```

```cpp
// Constructor Default 변경: Live Coding 후에도 기존 Instance에 자동 반영되지 않을 수 있음
AMyActor::AMyActor()
{
    MaxHealth = 200.0f; // 이미 존재하는 Instance는 여전히 100일 수 있음
}
```

Live Coding의 Object Reinstancing은 기존 Object Instance를 새 버전으로 교체하는 방식으로 동작한다. 이 과정에서 Reinstance된 Object의 Pointer나 Cache를 직접 관리하는 코드가 있다면, 그 참조가 옛 Instance를 계속 가리키고 있지 않은지 별도로 점검해야 한다. 이는 "Live Coding이 구조 변경을 지원하는가"와 "현재 Editor Session의 기존 Object/Blueprint 상태까지 항상 완전히 신뢰할 수 있는가"가 서로 다른 질문이라는 것을 보여준다.

## 언제 사용하는가

### Live Coding을 우선 쓰는 경우
함수 Body 수정, 단순 로컬 계산/로그 수정처럼 영향 범위가 좁을 때. `.cpp` Constructor Default 변경도 가능하지만, 기존 Instance 값은 Live Coding만으로 자동 반영되지 않을 수 있으므로 새 Instance 생성이나 Editor 재실행으로 CDO/Blueprint Default를 별도 확인한다.

### 일반 Build + Editor 재시작을 우선하는 경우
`UCLASS` 상속/구조 변경, Default Subobject 추가/구조 변경, `.Build.cs` Dependency 변경처럼 CDO·Blueprint Generated Class·Reinstancing 영향 범위가 넓은 경우. "Live Coding이 못 한다"는 뜻이 아니라, 영향 범위가 넓어 깨끗한 Session에서 한 번 더 검증한다는 판단이다.

### Clean Build를 쓰는 경우
Header/Generated Code를 수정했는데 기존 Build 결과와 현재 Source 상태가 맞지 않는 것으로 의심될 때. 정상 Incremental Build로 먼저 재시도하고, 문제가 지속되면 필요 범위의 Generated/Intermediate Artifact를 정리하는 진단 수단으로 쓴다. 습관적으로 반복하면 Incremental Build의 시간 이점을 잃는다.

## 변경 종류별 선택 기준

| 변경 상황 | 1차 선택 | 최종 검증 / 주의 |
|---|---|---|
| 함수 Body 수정 | Live Coding | 동작 확인 후 계속 개발 |
| `.cpp` Constructor Default 변경 | Live Coding 가능 | 기존 Instance 값은 별도 확인 |
| `UPROPERTY` 추가/타입 변경 | Enable Reinstancing이 켜진 환경에서 가능 | Blueprint/CDO 영향 때문에 재시작 Build 권장 |
| `UFUNCTION` Signature 변경 | Enable Reinstancing이 켜진 환경에서 가능 | Blueprint Node/Generated State 재검증 |
| `UCLASS` 상속/구조 변경 | 일반 Build 우선 | Editor 재시작 후 확인 |
| Default Subobject 구조 변경 | 일반 Build 우선 | CDO/Blueprint Component Tree 확인 |
| `.Build.cs` Dependency 변경 | 일반 Build | UBT Module Graph 재평가 필요 |
| Generated Code/UHT 상태 의심 | Editor 종료 → 일반 Build | 필요 시 Intermediate 재생성 |
| 평소 반복 개발 | Incremental Build | 기본 방식 |

## Build 방식을 선택하는 질문

```text
1. 단순 함수 구현 변경인가? → Yes: Live Coding 우선
2. Reflection/Class Layout이 바뀌는가? → Yes: Enable Reinstancing 설정과 지원 범위 확인, 깨끗한 Editor Restart Build로 최종 확인
3. Module Dependency가 바뀌었는가? → Yes: 일반 Build
4. Source는 맞는데 Generated/Intermediate State가 의심되는가? → Yes: Clean/Regen을 진단 수단으로 사용
```

## 헷갈리기 쉬운 부분

- Live Coding 후 Constructor Default 변경이 기존 Instance에도 즉시 반영됐다고 가정하는 것 — Reinstancing된 Object Pointer/Cache를 직접 관리하는 코드가 있다면 별도 정리가 필요할 수 있다.
- `UPROPERTY`/`UFUNCTION` 구조 변경도 Live Coding으로 가능하다고 해서 Blueprint/CDO 영향까지 항상 안전하다고 가정하는 것.
- 매번 습관적으로 Clean Build를 실행해서 Incremental Build의 이점을 스스로 없애는 것.
- Hot Reload를 Live Coding과 완전히 같은 기능으로 취급하는 것.

## 프로젝트 메모

변경 종류별 실제 Build 시간/성공 여부를 아직 실측하지 않았다. 함수 Body, `UPROPERTY` 변경, Header Signature 변경, `Build.cs` 변경, Generated Code 문제 각각의 실측표는 만들지 않고 비워둔다.

## Hot Reload와의 관계

Live Coding을 비활성화하면 Editor는 Hot Reload 방식으로 대체한다. 두 기능 모두 "Editor를 완전히 종료하지 않고 Native Code 변경을 반영한다"는 목적은 같지만 내부 Reload 방식은 다르다. 현재 반복 개발에서는 Live Coding을 우선 사용하고, 구조 변경이나 Reload State가 의심되면 Editor를 종료하고 정상 Build로 검증하는 편이 더 명확하다. 즉 Hot Reload를 별도의 "추천 기본 Build 방식"으로 두기보다, 기존 Runtime Reload 메커니즘을 이해하기 위한 비교 대상으로 둔다.

## 정리

Build 방식 선택은 "이 기능이 가능한가"가 아니라 "현재 변경을 어떤 방식으로 검증하는 것이 가장 안전하고 빠른가"로 판단해야 하며, 평소 개발은 Incremental + Live Coding을 기본으로 하고 구조 변경은 일반 Build + Editor 재시작으로 최종 검증한다.

## 왜 "가능 여부"만으로 판단하면 안 되는가

Live Coding이 Reflection 구조 변경까지 처리할 수 있다는 사실 자체는 "이 방식을 항상 써도 된다"는 뜻이 아니다. Reinstancing은 CDO, Blueprint Generated Class, 기존 Object Instance까지 영향을 주는 넓은 범위의 작업이라서, 그 영향이 실제로 의도대로 반영됐는지 확인하는 비용이 함수 Body 하나 바꾸는 것보다 훨씬 크다. 따라서 "가능한가"라는 질문보다 "지금 이 변경을 검증하는 데 드는 시간과 위험이 어느 방식에서 더 적은가"라는 질문이 실제 선택 기준이 된다.

## 관련 문서

- [Unreal 빌드 파이프라인: 로그로 실패 단계 판별하기](Unreal%20빌드%20파이프라인%20로그로%20실패%20단계%20판별하기.md)

## 참고 자료

- https://dev.epicgames.com/documentation/en-us/unreal-engine/using-live-coding-to-recompile-unreal-engine-applications-at-runtime
