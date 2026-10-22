# FVector FRotator FTransform

## 개념과 원리

위치와 회전을 다룰 때 세 타입의 역할을 먼저 구분하면 편하다.
- `FVector`: 3차원 위치·방향·크기 같은 벡터 값.
- `FRotator`: Pitch·Yaw·Roll의 오일러 각 회전 표현.
- `FTransform`: 이동, 회전, 스케일을 하나로 묶은 변환 정보.
`FVector` 자체가 항상 월드 좌표라는 뜻은 아니고, 어떤 공간의 값인지 호출 문맥에 따라 달라진다.

## 위치와 방향은 혼동하지 않기

`FVector`가 저장하는 값이 위치인지 방향인지는 타입 자체가 아니라 사용한 함수로 판단한다. 예를 들어 `GetActorLocation()`이 반환한 Vector는 위치이고, `GetActorForwardVector()`가 반환한 Vector는 정규화된 방향 벡터다.

`FTransform`을 다른 Transform에 적용할 때는 어느 좌표계를 기준으로 합성하는지 확인해야 한다. 단순히 위치·회전·크기를 묶는 구조체라는 설명만으로는 실제 부착 문제를 해결하기 어렵다.

## 언제 사용하는가

- Actor 위치와 방향을 계산할 때.
- 카메라와 메시의 상대 위치를 조정할 때.
- Socket에 붙일 물체의 상대 Transform을 처리할 때.

## 코드 예시

```cpp
FVector Location(100.f, 0.f, 50.f);
FRotator Facing(0.f, 90.f, 0.f);
FTransform Transform(Facing, Location, FVector(1.f));
```

## 주의할 점

회전 계산을 할 때 Pitch/Yaw/Roll을 XYZ 위치 축과 일대일로 같은 의미라고 생각하면 혼동하기 쉽다.

## 관련 문서

- [World Space와 Local Space](../2026-09-14/World%20Space와%20Local%20Space.md)
- [FQuat](../2026-09-15/FQuat와%20Quaternion.md)
