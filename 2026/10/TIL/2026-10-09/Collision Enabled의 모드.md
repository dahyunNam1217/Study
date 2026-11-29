# Collision Enabled의 모드

## 개념과 원리

Unreal의 Collision Enabled 설정은 충돌 쿼리와 물리 시뮬레이션 참여 여부를 구분한다.
- `No Collision`: 충돌 처리 없음.
- `Query Only`: Overlap·Trace·Sweep 등 공간 질의에 사용.
- `Physics Only`: 물리 시뮬레이션 쪽 충돌에 사용.
- `Query and Physics`: 공간 질의와 물리 시뮬레이션에 모두 참여.
- `Probe Only`: 접촉 데이터를 만들 수 있지만 공간 질의나 물리적 충돌 반응에는 참여하지 않음.
- `Query and Probe`: 공간 질의와 접촉 데이터 생성에 참여하지만 물리적 충돌 반응은 없음.
단순히 Block/Overlap 설정만으로 모든 충돌 방식이 결정되는 것은 아니다.

## Collision Response와 다른 설정

Collision Enabled는 해당 컴포넌트가 공간 질의, 접촉 데이터 생성, 물리 반응 중 어디에 참여할지를 결정하고, 채널별 Response는 다른 대상과 **Block / Overlap / Ignore** 중 어떻게 반응할지를 결정한다.

예를 들어 감지용 Sphere는 `Query Only`로 두고 Pawn 채널은 `Overlap`으로 설정하는 방식이 가능하다. 둘은 서로 다른 단계의 설정이다.

## 언제 사용하는가

- 보이지 않는 감지 영역을 만들 때.
- 물리적으로 밀리는 메시와 쿼리용 콜리전을 구분할 때.
- Trace가 맞지 않거나 Ragdoll이 예상과 다르게 충돌할 때.

## 함께 보면 좋은 내용

[Physics Asset과 Ragdoll](../2026-10-08/Physics%20Asset%EA%B3%BC%20Ragdoll.md), [Line Trace와 Sweep과 Overlap](Line%20Trace와%20Sweep과%20Overlap.md)의 기초 설정이다.

## 헷갈리기 쉬운 점

Query/Physics 모드는 컴포넌트가 어떤 처리에 참여할지 정한다. Block/Overlap/Ignore 응답은 대상 채널과의 상호작용을 정한다.
