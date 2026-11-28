# TSubclassOf와 TSoftClassPtr

## 개념과 원리

두 타입 모두 특정 클래스 계열을 다루지만 참조 방식이 다르다.
- `TSubclassOf<T>`: `T`를 상속하는 클래스를 타입 제한과 함께 참조한다.
- `TSoftClassPtr<T>`: 클래스 에셋에 대한 소프트 참조를 보관하며 필요할 때 로딩할 수 있다.
Blueprint 클래스 자산을 설정으로 선택할 때 이런 타입을 자주 보게 된다.

## 클래스를 가리키되 로딩 조건은 다름

`TSubclassOf<ABase>`는 `ABase`에서 파생된 클래스를 가리키는 타입으로, 잘못된 계열을 설정하지 않도록 제한하는 데 도움을 준다.

`TSoftClassPtr<ABase>`는 Soft 경로 참조로 클래스를 지정한다. 선택한 클래스가 아직 로드되지 않았을 수 있으므로 사용 전에 적절한 로딩 절차가 필요하다. 두 타입은 클래스 계열 제한이라는 공통점이 있지만 로딩 의존성 면에서 차이가 있다.

## 언제 사용하는가

- 어떤 종류의 Actor를 Spawn할지 에디터에서 지정할 때.
- 실제 객체 인스턴스가 아닌 클래스 종류만 저장할 때.
- 로딩 시점을 조절하려는 에셋 참조를 설계할 때.

## 간단한 예시

```cpp
UPROPERTY(EditDefaultsOnly)
TSubclassOf<AActor> SpawnClass;

UPROPERTY(EditDefaultsOnly)
TSoftClassPtr<AActor> DeferredClass;
```

## 관련 개념

[Hard Reference와 Soft Reference](../2026-09-21/Hard%20Reference%EC%99%80%20Soft%20Reference.md)의 로딩 차이와 이어진다. `TSubclassOf`는 UObject 인스턴스를 가리키는 포인터가 아니다.

## 주의할 점

소프트 클래스 참조에 저장된 에셋은 즉시 메모리에 로드됐다고 가정하면 안 된다. `SpawnActor` 전에 클래스가 준비됐는지 확인해야 한다.
