# Unreal Reflection System

`GENERATED_BODY`, `UCLASS`·`USTRUCT`·`UENUM`, `UPROPERTY`, `UFUNCTION`, CDO, UObject 참조 문서를 묶는 상위 문서다.

## 공부하게 된 이유

`UCLASS`, `UPROPERTY`, `UFUNCTION`, `GENERATED_BODY`, `StaticClass`, `GetClass`를 각각 따로 쓰고 있었다. 이것들은 독립된 문법이 아니라 Unreal의 Reflection·타입 시스템 위에서 이어져 있었다. 개별 지정자보다 전체 흐름을 먼저 정리했다.

```text
Reflection 선언 → UHT가 메타데이터 수집 → Generated Header·Source 생성
→ 원본 + Generated 코드 컴파일·링크 → 런타임 타입 정보
→ Blueprint, 에디터, 직렬화, GC, RPC가 사용
```

## 왜 별도 시스템이 필요한가

표준 C++의 RTTI는 Property 목록, 함수 메타데이터, 에디터 노출, Blueprint 노드 생성, 직렬화 스키마, GC 참조, 네트워크 메타데이터를 제공하지 않는다. 그래서 Unreal은 매크로로 선언을 표시하고 UHT가 그 정보를 모은다.

매크로 자체가 런타임 기능은 아니다. **UHT와 엔진에게 필요한 스키마와 정책을 선언**하는 것이다.

## 단계별로 보기

| 단계 | 하는 일 |
|---|---|
| 선언 | 타입은 `UCLASS`·`USTRUCT`·`UENUM`·`UINTERFACE`, 멤버는 `UPROPERTY`·`UFUNCTION`으로 표시 |
| UHT | 타입 이름, 부모, Property, 함수, 지정자, RPC 정보 수집. 컴파일러를 대신하지 않는다 |
| Generated Code | `.generated.h`와 Module 단위 `.gen.cpp` 생성. `GENERATED_BODY()`가 선언과 연결 ([상세](GENERATED_BODY와%20.generated.h.md)) |
| 컴파일·링크 | Generated Code도 빌드 입력의 일부. 선언 오류는 UHT에서, 선언과 정의의 불일치는 컴파일러·링커에서 드러남 |
| 런타임 | `StaticClass()`, `GetClass()`로 `UClass`, `FProperty`, `UFunction`, `UScriptStruct`, `UEnum`에 접근 |

## Reflection을 쓰는 엔진 기능

| 기능 | 쓰는 정보 |
|---|---|
| Blueprint | `Blueprintable`, `BlueprintType`, `BlueprintCallable`, `BlueprintReadOnly` |
| 에디터 Details | `EditAnywhere`, `Category`, `ClampMin`, `UIMin` |
| 직렬화 | Reflection된 Property로 객체 상태 저장 |
| GC | UObject 참조 Property와 포인터 종류로 참조 그래프 구성 |
| 네트워크 | `Replicated`, `ReplicatedUsing`, `Server` / `Client` / `NetMulticast` |

Reflection은 기능 하나가 아니라 여러 엔진 시스템이 함께 쓰는 **타입 메타데이터 기반**이다.

## 메타데이터는 런타임 검증이 아니다

Epic 문서는 메타데이터가 에디터 전용이며 게임 로직이 런타임 메타데이터에 의존하면 안 된다고 경고한다.

```cpp
UPROPERTY(EditAnywhere, meta = (UIMin = "0", UIMax = "10", ClampMin = "0", ClampMax = "100"))
float Damage;
```

`UIMin`·`UIMax`는 슬라이더 범위(0~10), `ClampMin`·`ClampMax`는 에디터에서 입력할 수 있는 값의 제한(0~100)이다. 둘은 다르다. 그리고 둘 다 에디터 입력을 돕는 정보일 뿐, 게임 규칙의 `FMath::Clamp(Damage, 0.f, 100.f)` 같은 런타임 검증을 대신하지 않는다.

## 등록과 노출은 다르다

이 원칙이 Reflection 전체에서 반복된다.

| 하는 일 | 결정하는 것 |
|---|---|
| Reflection 등록 | `UCLASS()`, `UPROPERTY()` |
| Blueprint 부모로 쓸 수 있는가 | `Blueprintable` |
| Blueprint 변수 타입으로 쓸 수 있는가 | `BlueprintType` |
| 에디터·Blueprint에서 보이는가 | `EditAnywhere`, `BlueprintReadOnly` 등 |

## CDO와 UObject 참조

`UClass`에는 Class Default Object가 연결된다. Reflection이 "이 타입에 어떤 Property가 있는가"를 알려 준다면, CDO는 "그 기본값이 무엇인가"를 가진 템플릿이다([CDO와 Class Defaults](../2026-07-28/CDO와%20Class%20Defaults.md)).

UObject 참조는 Property Reflection과 포인터 종류가 함께 동작한다. `UPROPERTY() TObjectPtr<>`는 GC가 추적하는 강한 참조가 되고, `TWeakObjectPtr`는 대상의 수명을 늘리지 않는다([UObject Reference와 TObjectPtr](../2026-07-28/UObject%20Reference와%20TObjectPtr.md)).

## 문제가 생기면 어디부터 볼까

| 증상 | 확인 |
|---|---|
| Blueprint에서 클래스가 안 보임 | `Blueprintable` / `BlueprintType` |
| Details에 Property가 안 보임 | `UPROPERTY` 에디터 지정자 |
| Blueprint에서 함수를 못 부름 | `UFUNCTION(BlueprintCallable)` |
| `GENERATED_BODY`에 빨간 줄 | 실제 빌드와 UHT 로그 |
| 런타임에 UObject 참조가 사라짐 | 포인터 종류, `UPROPERTY` 여부, GC 수명 |

## 정리

- Reflection은 타입·Property·함수 메타데이터를 엔진과 에디터가 쓰게 하는 기반이다.
- 선언 → UHT → Generated Code → 컴파일·링크 → 런타임 타입 정보 순서로 이해한다.
- Generated Code가 전부 `.generated.h`에 있는 것은 아니다.
- Reflection 등록과 Blueprint·에디터 노출은 서로 다른 지정자가 제어한다.

## 관련 문서

- [UCLASS / USTRUCT / UENUM](UCLASS%20USTRUCT%20UENUM.md)
- [UPROPERTY와 Property System](UPROPERTY와%20Property%20System.md)
- [UFUNCTION과 함수 Reflection](../2026-07-28/UFUNCTION과%20함수%20Reflection.md)

## 참고 자료

- [Epic Games - Reflection System](https://dev.epicgames.com/documentation/unreal-engine/reflection-system-in-unreal-engine)
- [Epic Games - Objects](https://dev.epicgames.com/documentation/en-us/unreal-engine/objects-in-unreal-engine)
- [Epic Games - Metadata Specifiers](https://dev.epicgames.com/documentation/en-us/unreal-engine/metadata-specifiers-in-unreal-engine)
