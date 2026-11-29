# UAnimInstance 생명주기

## 개념과 원리

`UAnimInstance`는 Skeletal Mesh에 연결된 Animation Blueprint의 런타임 인스턴스 기반 클래스다. C++에서는 `NativeInitializeAnimation()`으로 초기 참조를 설정하고 `NativeUpdateAnimation(float DeltaSeconds)`에서 속도·공중 상태처럼 애니메이션에 필요한 값을 갱신할 수 있다.
실제 포즈를 그리는 것은 AnimGraph의 역할이므로 게임 로직과 애니메이션 데이터 계산을 구별하는 편이 좋다.

## 참조를 얻는 시점

`NativeInitializeAnimation()`은 Animation Instance가 초기화될 때 기본 참조를 준비하는 데 사용할 수 있다. 다만 Mesh가 새 Owner를 얻거나 네트워크 Pawn이 아직 준비되지 않았다면 참조가 없을 수 있다.

`NativeUpdateAnimation()`은 반복 갱신되므로 매번 복잡한 검색이나 캐스트를 수행하는 대신 필요한 참조와 데이터의 책임을 정리하는 편이 좋다. 스레드에서 애니메이션을 갱신하는 방식까지 확장하면 접근 가능한 데이터에 별도 제약이 생길 수 있다.

## 언제 사용하는가

- 캐릭터 속도나 낙하 상태를 AnimGraph에 전달할 때.
- Animation Blueprint에서 매번 Cast하는 작업을 줄이고 싶을 때.
- 애니메이션용 변수의 초기화 시점을 정리할 때.

## 간단한 예시

```cpp
void UMyAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
    Super::NativeUpdateAnimation(DeltaSeconds);
    APawn* Pawn = TryGetPawnOwner();
    if (!Pawn)
    {
        Speed = 0.0f;
        return;
    }

    Speed = Pawn->GetVelocity().Size2D();
}
```

## 다른 학습 내용과 연결

[Animation Blueprint와 AnimGraph](Animation%20Blueprint와%20AnimGraph.md), [Locomotion과 이동 파라미터](../../../10/TIL/2026-10-01/Locomotion%EA%B3%BC%20%EC%9D%B4%EB%8F%99%20%ED%8C%8C%EB%9D%BC%EB%AF%B8%ED%84%B0.md)와 연관된다.

## 정리하면서 확인할 점

애니메이션 인스턴스가 초기화됐더라도 PawnOwner가 항상 유효한 것은 아니다. 초기화·업데이트 양쪽에서 참조 유효성을 확인해야 한다.
