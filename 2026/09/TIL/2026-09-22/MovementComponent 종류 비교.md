# MovementComponent 종류 비교

## 개념과 원리

MovementComponent는 움직임 처리의 공통 기반을 제공하며 목적에 따라 구현이 나뉜다.
- `UFloatingPawnMovement`: 단순한 Pawn 이동.
- `URotatingMovementComponent`: 지속적 회전.
- `UInterpToMovementComponent`: 지정한 제어 지점 사이의 이동.
- `UProjectileMovementComponent`: 발사체 이동.
- `UCharacterMovementComponent`: 걷기·점프·중력 등 Character 이동.
이름이 비슷해도 충돌 처리와 네트워크 동작은 동일하지 않다.

## 기본 컴포넌트 선택

- `UFloatingPawnMovement`: 비행형·자유 이동 Pawn에 적용하기 쉬운 기본 이동 컴포넌트다. CharacterMovement와 같은 걷기·중력·네트워크 기능을 자동 제공한다고 생각하면 안 된다.
- `UProjectileMovementComponent`: 발사체의 속도·중력·바운스를 다룬다.
- `URotatingMovementComponent`: 일정한 각속도 회전에 사용한다.
- `UInterpToMovementComponent`: 지정한 제어점 사이를 움직이는 패턴을 구성한다.

같은 MovementComponent라도 기본 제공 기능과 복제 처리 범위가 다르다.

## 언제 사용하는가

- 간단한 회전 장애물이나 발사체를 만들 때.
- 직접 Tick으로 위치를 바꾸는 대신 전용 이동 컴포넌트를 검토할 때.
- Pawn과 Character 중 어떤 것을 기반으로 만들지 결정할 때.

## 다른 학습 내용과 연결

기존 `Pawn 컴포넌트 구성`, `AddMovementInput` 관련 TIL과 연결된다. 특히 `CharacterMovementComponent`는 Character의 기본 이동 시스템이다.

- [Pawn 컴포넌트 구성](../2026-09-01/Pawn%20컴포넌트%20구성%20-%20Capsule,%20SkeletalMesh,%20FloatingPawnMovement,%20SpringArm,%20Camera.md)
- [입력을 실제 이동으로: AddMovementInput과 CharacterMovementComponent](../../../07/TIL/2026-07-29/입력을%20실제%20이동으로%20AddMovementInput과%20CharacterMovementComponent.md)

## 헷갈리기 쉬운 점

`AddMovementInput()`만 호출한다고 모든 Pawn이 자동 이동하는 것은 아니다. 실제 입력 누적을 어떻게 이동에 반영하는지는 MovementComponent와 Pawn 구현에 따라 다르다.
