# Physics Asset과 Ragdoll

## 개념과 원리

Physics Asset은 Skeletal Mesh의 본을 기준으로 충돌 바디와 제약(Constraint)을 구성하는 에셋이다. Ragdoll은 이 물리 바디와 제약을 활용해 캐릭터가 관절을 가진 물체처럼 움직이도록 하는 표현 방식이다.
Skeletal Mesh를 사용하는 캐릭터라도 적절한 Physics Asset과 물리 설정이 없으면 기대한 Ragdoll 동작이 나오지 않을 수 있다.

## Ragdoll을 구성하는 요소

- Body: 본을 따라 움직일 물리 충돌 형상과 질량 등의 속성.
- Constraint: 본 사이의 움직임을 어느 범위까지 허용할지 정하는 제약.
- Skeletal Mesh 설정: 어느 본부터 물리 시뮬레이션을 적용할지 선택.

캐릭터가 사망하면서 Ragdoll로 전환한다면 기존 CharacterMovement·Capsule 충돌과 Mesh 물리 충돌을 어떻게 분리할지 함께 살펴봐야 한다. 물리 시뮬레이션이 켜졌다고 복잡한 물리 포즈가 네트워크에서 자동으로 동일해지는 것은 아니다.

## 언제 사용하는가

- 캐릭터가 사망할 때 물리적으로 쓰러지게 할 때.
- 공격 충격에 몸이 흔들리거나 밀리는 연출을 만들 때.
- 특정 본의 움직임이 이상하거나 바닥을 뚫는 문제를 살펴볼 때.

## 다른 학습 내용과 연결

[Collision Enabled의 모드](../2026-10-09/Collision%20Enabled%EC%9D%98%20%EB%AA%A8%EB%93%9C.md)와 연결된다. 움직임을 물리로 전환할 때는 기존 Capsule과 Mesh의 충돌 관계도 함께 확인해야 한다.

## 주의할 점

Physics Asset이 있다고 해서 모든 본이 물리 시뮬레이션을 하는 것은 아니다. Body·Constraint 구성, 물리 활성화 부위와 충돌 설정을 확인한다.
