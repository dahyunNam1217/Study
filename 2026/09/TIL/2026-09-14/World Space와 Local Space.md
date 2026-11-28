# World Space와 Local Space

## 개념과 원리

월드 좌표는 레벨 전체를 기준으로 한 위치·회전이며, 로컬(상대) 좌표는 부모 컴포넌트나 기준 Transform에 대한 값이다.
같은 위치를 나타내더라도 어느 공간을 기준으로 하는지에 따라 숫자가 달라진다. 부모 컴포넌트가 이동하거나 회전하면 자식의 월드 Transform도 영향을 받는다.

## 좌표계 변환의 방향

World Space는 레벨 전체에서 공유하는 기준이고, Local Space는 부모 또는 객체를 기준으로 상대적인 위치를 표현한다.

예를 들어 캐릭터 손에 부착한 무기의 상대 위치 `(0, 0, 0)`은 월드 원점이 아니라 손 소켓의 기준 위치를 뜻한다. 공간을 혼동하면 회전한 캐릭터에서 무기가 엉뚱한 방향으로 이동할 수 있다.

`FTransform::TransformPosition`과 `InverseTransformPosition`처럼 어느 방향으로 변환하는지 구분하는 API가 있다.

## 언제 사용하는가

- 무기를 손 소켓에 부착하면서 위치가 어긋날 때.
- 캐릭터 방향 기준으로 전방·우측 위치를 계산할 때.
- 카메라가 부모 컴포넌트를 따라 회전하도록 구성할 때.

## 간단한 예시

```cpp
// 부모에 붙은 컴포넌트의 위치 확인
FVector World = Mesh->GetComponentLocation();
FVector Relative = Mesh->GetRelativeLocation();
```

## 다른 학습 내용과 연결

[FVector FRotator FTransform](../2026-09-11/FVector%20FRotator%20FTransform.md)과 함께 공부하면 좋다. `GetActorLocation`과 `GetRelativeLocation`을 같은 기준의 값으로 비교하지 않는 것이 중요하다.

## 주의할 점

`SetWorldLocation`과 `SetRelativeLocation`은 기준 좌표계가 다르다. 회전·스케일이 있는 부모에 붙어 있을 때 차이가 더 분명해진다.
