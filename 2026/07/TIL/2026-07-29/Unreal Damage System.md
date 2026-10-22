# Unreal Damage System

## 공부하게 된 이유

`AActor::TakeDamage()`의 반환값을 "엔진이 실제로 깎은 HP"로 이해하고 있었다. 그런데 `AActor`는 기본적으로 체력 변수를 갖고 있지 않고 HP를 자동으로 줄이지도 않는다. **피해 전달과 체력 변경은 다른 책임**이었다.

| | 책임 |
|---|---|
| Unreal Damage System | 피해 이벤트를 Actor에 전달하는 경로 |
| HealthComponent | 그 피해를 게임 상태에 어떻게 반영할지 결정 |

## ApplyDamage와 TakeDamage

```cpp
UGameplayStatics::ApplyDamage(TargetActor, BaseDamage, EventInstigator, DamageCauser, UDamageType::StaticClass());
```

| 인자 | 의미 | 투사체 예 |
|---|---|---|
| DamagedActor | 피해 받을 대상 | 적 |
| BaseDamage | 기본 피해량 | |
| EventInstigator | 책임이 있는 Controller | 쏜 플레이어의 PlayerController |
| DamageCauser | 직접 피해를 준 Actor | 투사체 |
| DamageTypeClass | 피해 종류 | |

`ApplyDamage()`는 Blueprint에서 `BlueprintAuthorityOnly`로 노출된다. 대상 Actor의 `TakeDamage()`가 호출되고, 반환값은 "실제로 적용된 피해량"이라는 의미지만 그것이 체력 감소량이라는 보장은 없다. 체력 감소량은 프로젝트의 체력 로직이 정한다.

## 들어온 피해, 적용된 피해, 체력 변화량

방어구가 10을 막으면 들어온 피해 30에 체력 변화는 20이고, 무적이면 0이다.

| 값 | 의미 |
|---|---|
| Incoming Damage | 들어온 공격 정보 |
| Applied Damage | 게임 규칙을 거쳐 유효하다고 판단한 피해 |
| Health Delta | 실제 체력 변화량 |

## 체력 변경은 Component에 맡긴다

```cpp
float AMyCharacter::TakeDamage(float DamageAmount, const FDamageEvent& DamageEvent,
                               AController* EventInstigator, AActor* DamageCauser)
{
    const float BaseAppliedDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

    if (!HealthComponent)
    {
        return BaseAppliedDamage;
    }

    return HealthComponent->ApplyDamage(BaseAppliedDamage);
}

float UHealthComponent::ApplyDamage(float DamageAmount)
{
    const float OldHealth = CurrentHealth;
    CurrentHealth = FMath::Clamp(CurrentHealth - DamageAmount, 0.0f, MaxHealth);
    return OldHealth - CurrentHealth; // 실제로 줄어든 체력
}
```

`TakeDamage`는 피해 진입점, HealthComponent는 체력 규칙이다. 반환값을 무엇으로 쓸지는 프로젝트가 정한다.

## OnTakeAnyDamage는 관찰용 Hook

`OnTakeAnyDamage`는 Actor가 어떤 방식으로든 피해를 받았을 때 호출되는 Delegate다. 체력을 자동으로 줄이지 않는다.

| | 용도 |
|---|---|
| `TakeDamage` Override | 피해 진입점 재정의. 필터링, Component 위임, 피해 종류별 규칙 |
| `OnTakeAnyDamage` 구독 | 피해 사실에 반응. 피격 반응, 사운드, 통계, 로그 |

`TakeDamage`와 `OnTakeAnyDamage` 양쪽에서 체력을 깎으면 한 번의 피해가 두 번 반영된다. **체력 변경의 진입점은 하나**로 정한다.

피해 형태에 따라 `ApplyPointDamage`(맞은 위치·방향), `ApplyRadialDamage`(폭발 반경)와 대응하는 `OnTakePointDamage`, `OnTakeRadialDamage`도 있다.

## 멀티플레이에서는 서버가 판정한다

```text
클라이언트 공격 요청 → 서버가 피격·유효성 판단 → 서버가 피해 적용 → 체력 변경
→ Replication → 클라이언트 UI·피격 반응
```

`ApplyDamage`가 보안을 해결해 주지는 않는다. 공격 가능한 상태인지, 거리와 피격이 유효한지, 대상이 유효한지, 쿨다운을 지켰는지는 서버가 검증한다.

```text
[서버]       ApplyDamage → TakeDamage → HealthComponent::ApplyDamage → CurrentHealth 변경
[클라이언트] OnRep_CurrentHealth → OnHealthChanged → HUD
```

피해 시스템은 전달 경로, HealthComponent는 상태 소유자, 위젯은 표현을 맡는다.

## 정리

- Damage System은 피해 이벤트 전달 경로이고, 체력 시스템을 자동으로 제공하지 않는다.
- `TakeDamage()` 반환값은 엔진이 깎은 HP가 아니다.
- 들어온 피해, 적용된 피해, 체력 변화량은 규칙에 따라 다를 수 있다.
- 체력 변경 진입점은 하나로 두고, `OnTakeAnyDamage`는 관찰에만 쓴다.

## 관련 문서

- [Component 기반 책임 분리](../../../08/TIL/2026-08-31/Component%20기반%20책임%20분리%20Composition%20over%20Inheritance.md)
- [Replication 기본 구조](../2026-07-14/Replication%20기본%20구조.md)

## 참고 자료

- [Epic Games - UGameplayStatics](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/UGameplayStatics)
- [Epic Games - AActor::TakeDamage](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/AActor/TakeDamage)
