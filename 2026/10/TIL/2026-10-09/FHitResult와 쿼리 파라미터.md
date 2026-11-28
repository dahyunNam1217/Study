# FHitResult와 쿼리 파라미터

## 개념과 원리

`FHitResult`는 Trace/Sweep 등의 충돌 검사 결과를 담는다. 맞은 Actor, Component, 충돌 위치, 표면 법선 같은 정보를 확인할 수 있다.
`FCollisionShape`는 Sphere·Capsule·Box 같은 검사 모양을 지정하며, `FCollisionQueryParams`는 무시할 Actor와 검사 옵션 등을 설정할 때 사용한다.

## Hit 위치 필드 구분

`Location`과 `ImpactPoint`는 항상 같은 의미는 아니다. Line Trace에서는 비슷하게 보일 수 있지만, Sweep에서는 모양의 위치와 실제 접촉 지점이 다를 수 있다.

`ImpactNormal`은 표면 충돌 방향을 이해할 때 유용하다. 이펙트 방향을 계산하는 코드에서는 Hit가 유효한지 확인한 뒤 어떤 위치·법선이 필요한지 선택해야 한다.

## 언제 사용하는가

- 투사체가 맞은 지점에 이펙트를 생성할 때.
- 공격자의 자기 자신을 Trace 대상에서 제외할 때.
- 거리나 충돌 표면의 방향을 기준으로 로직을 작성할 때.

## 간단한 예시

```cpp
FCollisionQueryParams Params;
Params.AddIgnoredActor(this);
FHitResult Hit;
if (GetWorld()->LineTraceSingleByChannel(
        Hit, Start, End, ECC_Visibility, Params))
{
    AActor* HitActor = Hit.GetActor();
}
```

## 다른 학습 내용과 연결

[Line Trace와 Sweep과 Overlap](Line%20Trace와%20Sweep과%20Overlap.md)의 결과 해석 단계다. 공간상에서 결과가 맞는지 확인할 때는 [Unreal 디버그 출력](../../../09/TIL/2026-09-07/Unreal%20%EB%94%94%EB%B2%84%EA%B7%B8%20%EC%B6%9C%EB%A0%A5.md)을 이용할 수 있다.

## 구분할 부분

검사가 실패했다면 `FHitResult`의 Actor나 ImpactPoint를 성공한 값처럼 사용하지 않는다. 먼저 반환된 `bool`과 결과 유효 여부를 확인한다.
