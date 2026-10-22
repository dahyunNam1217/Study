# Class Reference와 Object Reference

## 공부하게 된 이유

`TSubclassOf<APawn>`과 `TObjectPtr<AWeapon>`을 각각 다른 곳에서 쓰다가, 이 둘이 "클래스 자체를 가리키는 것"과 "인스턴스를 가리키는 것"이라는 서로 다른 층위라는 것을 정리했다.

## 개념과 원리

- **Class(클래스)**: 객체가 어떤 설계도를 따르는지에 대한 메타 정보. `StaticClass()`가 반환하는 것이 바로 이 정보(`UClass`)다.
- **Instance(인스턴스)**: `SpawnActor`/`NewObject`로 실제 메모리에 생성된 객체.
- `TSubclassOf<T>`는 "T 또는 T의 파생 클래스 중 어떤 것인가"를 저장하는 Class Reference다. `UClass*`와 달리 컴파일 타임 타입 체크가 있어, `AWeapon`과 무관한 클래스를 대입하면 컴파일 에러가 나고, 에디터 드롭다운도 해당 파생 클래스만 표시한다.
- `TObjectPtr<T>`(또는 `T*`)는 이미 존재하는 구체적인 객체를 가리키는 Object Reference다.
- 판단 기준: 이 변수가 "나중에 인스턴스를 새로 생성하기 위한 설계도"인가(TSubclassOf), 아니면 "이미 존재하는 특정 객체를 계속 참조"하는가(TObjectPtr).

| 타입 | 가리키는 대상 | 비유 |
|---|---|---|
| `TSubclassOf<AWeapon>` | 클래스(설계도) | "장검이라는 종류" |
| `TObjectPtr<AWeapon>` | 인스턴스(실체) | "지금 들고 있는 이 장검" |

## 코드 예시

```cpp
UPROPERTY(EditAnywhere)
TSubclassOf<AWeapon> WeaponClass; // "어떤 종류의 무기인가"

UPROPERTY()
TObjectPtr<AWeapon> CurrentWeapon; // "지금 들고 있는 그 무기"

// WeaponClass(설계도)로 Instance(실체)를 생성
AWeapon* NewWeapon = GetWorld()->SpawnActor<AWeapon>(WeaponClass);
CurrentWeapon = NewWeapon;
```

## 언제 사용하는가

- 언제 `TSubclassOf`? "어떤 종류를 쓸 것인가"를 저장하고, 그 정보로 나중에 인스턴스를 생성해야 할 때(예: `GameMode`의 `DefaultPawnClass`).
- 언제 `TObjectPtr`? 이미 생성된 특정 객체(현재 들고 있는 무기, 부착된 Component 등)를 계속 참조해야 할 때.
- `TSubclassOf`와 `UClass*`의 차이? 둘 다 클래스 정보를 담지만, `UClass*`는 타입 체크 없이 아무 클래스나 대입할 수 있고 에디터 드롭다운도 필터링되지 않는다. `TSubclassOf<AWeapon>`은 `AWeapon` 파생 클래스만 대입 가능하도록 컴파일 타임에 제한한다.
- 주의: "장검 클래스"를 저장할 자리에 `AWeapon*`(인스턴스 포인터)을 써서 특정 인스턴스 하나만 가리키게 되거나, 반대로 "지금 들고 있는 무기"를 `TSubclassOf`로 저장해서 실제 상태(내구도 등)에 접근할 방법이 없어지는 것.

## 정리

`TSubclassOf<T>`는 클래스(타입) 정보를, `TObjectPtr<T>`는 실제 인스턴스를 가리키는 서로 다른 층위의 참조이며, "설계도가 필요한가 vs 이미 존재하는 객체를 참조해야 하는가"로 선택한다. `StaticClass()`가 반환하는 것도 인스턴스가 아니라 이 "클래스 정보(UClass)"라는 점이 이 구분의 근거다.

## 참고 자료

- https://dev.epicgames.com/documentation/unreal-engine/object-pointers-in-unreal-engine
