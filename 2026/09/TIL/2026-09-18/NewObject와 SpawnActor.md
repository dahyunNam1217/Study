# NewObject와 SpawnActor

## 개념과 원리

`NewObject<T>()`는 일반적인 `UObject` 계열 객체를 생성할 때 쓰는 API다. 반면 `SpawnActor<T>()`는 월드에 존재하는 `AActor` 인스턴스를 생성할 때 사용한다.
Actor에는 월드·Transform·생명주기 등이 연결되므로 단순 UObject 생성 방식과 같지 않다.

## 생성과 등록의 차이

`NewObject`의 Outer는 소유 범위와 이름 경로·참조 관계를 다루는 데 중요하다. Outer를 지정했다고 그 객체가 자동으로 GC에서 영구 보존되는 것은 아니다.

`SpawnActor`로 Actor를 만들면 레벨의 월드에 등록되는 생성 흐름을 따른다. 멀티플레이에서 모두에게 보여야 하는 Actor라면 서버에서 Spawn하고 복제 조건도 만족해야 한다. 함수 호출만으로 복제가 보장되지는 않는다.

## 언제 사용하는가

- 설정이나 작업용 UObject를 생성할 때.
- 게임 월드에 아이템·투사체·NPC를 등장시킬 때.
- 객체는 필요한데 월드에 배치되는 Actor여야 하는지 판단할 때.

## 간단한 예시

```cpp
// UObject 계열 객체
UMyObject* Data = NewObject<UMyObject>(this);

// 월드에 Actor 생성
AActor* Spawned = GetWorld()->SpawnActor<AActor>(
    SpawnClass, SpawnTransform);
```

## 다른 학습 내용과 연결

`CreateDefaultSubobject`는 보통 생성자에서 기본 컴포넌트를 만드는 용도로 사용하므로 `NewObject`나 `SpawnActor`와 또 구분해야 한다.

## 정리하면서 확인할 점

Actor를 `NewObject<AActor>()`로 만들면 일반적인 월드 Spawn 절차를 대신할 수 없다. 네트워크 게임에서는 생성 주체의 권한과 Replication도 별도로 고려해야 한다.
