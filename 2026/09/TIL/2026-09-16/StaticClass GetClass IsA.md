# StaticClass GetClass IsA

## 개념과 원리

세 API는 객체의 타입 정보를 다루지만 시작점이 다르다.
- `StaticClass()`: C++ 클래스 자체의 `UClass` 정보를 가져온다.
- `GetClass()`: 실제 UObject 인스턴스의 런타임 클래스를 가져온다.
- `IsA()`: 인스턴스가 특정 클래스 또는 그 하위 클래스의 객체인지 검사한다.
특히 Blueprint가 C++ 클래스를 상속하는 경우 `GetClass()`와 C++ 부모의 `StaticClass()`가 같은 결과라고 가정하면 안 된다.

## 클래스 정보를 묻는 질문 세 가지

- `AMyActor::StaticClass()`: 특정 C++ 클래스의 UClass 정보를 가져온다.
- `SomeActor->GetClass()`: 지금 생성되어 있는 객체의 실제 클래스 정보를 가져온다.
- `SomeActor->IsA(AMyActor::StaticClass())`: 객체가 이 클래스 또는 파생 클래스에 해당하는지 검사한다.

Blueprint에서 파생된 인스턴스는 `GetClass()`가 Blueprint 생성 클래스를 가리킬 수 있다. 단순 클래스 동등 비교와 상속 관계 검사는 결과가 다를 수 있다.

## 언제 사용하는가

- 객체가 어떤 Blueprint 파생 클래스로 생성됐는지 확인할 때.
- 특정 타입 계열만 처리하고 싶을 때.
- 클래스 정보 자체를 API에 전달할 때.

## 코드 예시

```cpp
UClass* BaseType = AActor::StaticClass();
UClass* ActualType = SomeActor->GetClass();
bool bIsActor = SomeActor->IsA(AActor::StaticClass());
```

## 주의할 점

`GetClass()`는 인스턴스가 있을 때 호출한다. `StaticClass()`는 클래스 타입에 대해 호출하는 형태다.

## 관련 문서

- [Cast와 런타임 타입 검사](Cast와%20런타임%20타입%20검사.md)
