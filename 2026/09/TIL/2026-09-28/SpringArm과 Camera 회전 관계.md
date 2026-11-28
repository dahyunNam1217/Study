# SpringArm과 Camera 회전 관계

## 개념과 원리

SpringArm은 Camera를 일정 거리 떨어진 위치에 두고 충돌 등을 고려해 배치하는 용도로 자주 쓰인다. SpringArm의 `bUsePawnControlRotation`이나 부모 상속 옵션을 어떻게 설정하느냐에 따라 카메라가 Controller 회전을 따라가는 방식이 달라진다.
캐릭터 회전과 카메라 회전은 별개의 설정을 통해 결합하거나 분리할 수 있다.

## 설정 확인 순서

먼저 SpringArm의 부모가 누구인지, `bUsePawnControlRotation`이 켜져 있는지, Pitch·Yaw·Roll 상속 설정은 어떤지 확인한다. 그다음 Camera가 SpringArm 아래에 있는지와 상대 회전을 확인한다.

시점이 벽에 가까워질 때 SpringArm 길이가 짧아지는 현상은 카메라 충돌 처리 때문일 수 있다. 회전 문제와 카메라 거리 조절 문제를 나눠서 확인해야 한다.

## 언제 사용하는가

- TPS 카메라가 캐릭터 주위를 돌게 할 때.
- 시점 변환 시 카메라의 거리·각도를 바꿀 때.
- 카메라가 캐릭터 회전에 끌려가는 문제를 확인할 때.

## 간단한 예시

```cpp
SpringArm->bUsePawnControlRotation = true;
Camera->bUsePawnControlRotation = false;
```

## 함께 보면 좋은 내용

[ControlRotation과 ActorRotation](ControlRotation과%20ActorRotation.md) 및 [FPS TPS Quarter View](../2026-09-26/FPS%20TPS%20Quarter%20View.md)와 연결되는 카메라 구성 요소다.

## 헷갈리기 쉬운 점

SpringArm과 Camera의 상대 회전을 동시에 조정하면 예상보다 회전이 더해져 보일 수 있다. 각 컴포넌트가 어느 회전을 상속하는지 먼저 확인한다.
