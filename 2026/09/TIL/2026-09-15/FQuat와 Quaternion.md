# FQuat와 Quaternion

## 개념과 원리

`FQuat`는 회전을 사원수(Quaternion)로 표현하는 타입이다. `FRotator`처럼 사람이 직접 각도를 읽기는 어렵지만, 회전 합성이나 부드러운 회전 보간에서 유용하다.
오일러 각으로 회전을 누적할 때 생길 수 있는 짐벌락 문제를 피하는 데 도움이 된다. 그렇다고 `FQuat`을 사용하면 모든 회전 문제가 자동으로 해결되는 것은 아니다.

## 보간과 회전 합성

`FQuat::Slerp(A, B, Alpha)`는 두 회전 사이를 보간할 때 사용한다. 예제의 `Alpha = 0.5`는 두 회전 사이의 중간값을 의미한다.

Quaternion은 회전값을 안정적으로 표현하고 합성할 때 유용하다. 다만 회전 순서 자체가 사라지는 것은 아니다. 여러 회전을 곱할 때는 순서를 바꾸면 결과가 달라질 수 있다.

## 언제 사용하는가

- 캐릭터·카메라 회전을 부드럽게 보간할 때.
- 여러 축 회전을 합성할 때.
- `FRotator`를 반복 조작하는 코드에서 회전 표현 자체를 살펴볼 때.

## 간단한 예시

```cpp
FQuat Start = FQuat::Identity;
FQuat Target = FRotator(0.f, 90.f, 0.f).Quaternion();
FQuat Halfway = FQuat::Slerp(Start, Target, 0.5f);
```

## 함께 보면 좋은 내용

[FVector FRotator FTransform](../2026-09-11/FVector%20FRotator%20FTransform.md)의 회전 부분을 확장한 개념이다. Slerp는 Quaternion 사이를 구면 보간하는 방법으로 함께 공부할 만하다.

## 주의할 점

단순한 각도 표시에는 `FRotator`가 이해하기 쉽다. 저장·보간·표시 목적을 구분해서 회전 타입을 선택하면 된다.
