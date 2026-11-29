# Montage 종료 이벤트와 Branching Point

## 개념과 원리

Montage는 재생 완료·중단과 관련된 이벤트로 후속 동작을 연결할 수 있다. `OnMontageEnded` 같은 종료 이벤트는 콤보 상태를 해제하거나 행동을 마무리할 때 유용하다.
Branching Point는 Montage가 갱신되는 시점에 Notify를 처리하는 방식과 관련된다. 일반 Notify와는 타이밍 특성이 다를 수 있어 정밀한 분기가 필요할 때 구분한다.

Montage의 `Queued` Notify는 대기열을 거쳐 처리되며 비용이 낮은 편이다. `Branching Point`는 Montage 진행 중 동기 처리되어 시점에 민감한 분기에 적합하지만 비용이 더 크다. 이 구분은 별도 작업 스레드에서 실행된다는 뜻과는 다르다.

## 종료와 특정 시점 이벤트는 다름

`OnMontageEnded`는 재생이 끝나거나 중단된 뒤 정리할 때 쓰는 이벤트다. 종료 콜백에서 중단 여부를 확인할 수 있으므로 정상 완료와 강제 중단을 구분할 수 있다.

Branching Point는 Montage 처리 도중 필요한 시점에 이벤트를 전달하는 방식이다. 종료 이벤트를 대신하거나 모든 Notify를 같은 방식으로 바꾸어야 한다는 뜻은 아니다.

## 언제 사용하는가

- 공격 Montage가 끝난 뒤 다시 입력을 허용할 때.
- 동작 도중 다른 Montage로 중단됐는지 처리할 때.
- 특정 애니메이션 지점에서 Section 변경 등 분기가 필요할 때.

## 함께 보면 좋은 내용

[AnimNotify](../2026-10-02/AnimNotify.md), [Montage Section](Montage%20Section.md)의 연관 주제다. 종료 이벤트와 특정 시점 Notify는 역할이 다르다.

## 주의할 점

Montage가 정상 종료됐는지 중단됐는지 구분하지 않으면 상태 플래그를 잘못 해제할 수 있다. 델리게이트 바인딩 대상과 인스턴스 수명도 함께 살펴봐야 한다.
