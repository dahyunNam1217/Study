# AnimNotify

## 공부하게 된 이유

[Animation Montage](../2026-10-02/Animation%20Montage.md)에서 Montage가 시점을 알려주는 역할을 한다고 정리했다. 그 시점을 코드로 받는 방법이 AnimNotify다. 공격 판정을 Notify에 연결할 때 멀티플레이에서 무엇을 조심해야 하는지 함께 정리했다.

## Notify와 Notify State

| 종류 | 형태 | 예 |
|---|---|---|
| AnimNotify | 한 시점 | 발소리, 타격 순간, VFX 생성 |
| AnimNotifyState | 시작·Tick·종료가 있는 구간 | 무기 궤적 판정 구간, 입력 허용 구간 |

C++에서는 `UAnimNotify`를 상속하고 `Notify()`를 오버라이드한다.

## Notify는 모든 머신에서 실행된다

Notify는 그 애니메이션을 재생하는 모든 머신, 즉 서버와 각 클라이언트에서 각각 실행된다. 공격 판정을 Notify에서 바로 하면 클라이언트 수만큼 판정이 일어난다. 그래서 Notify는 **판정 시점을 알리는 신호**로만 쓰고, 판정은 서버가 한다.

Don't Melt의 공격 Notify는 다음처럼 작성했다.

```cpp
void UDMAnimNotify_AttackHit::Notify(
    USkeletalMeshComponent* MeshComp,
    UAnimSequenceBase* Animation,
    const FAnimNotifyEventReference& EventReference)
{
    Super::Notify(MeshComp, Animation, EventReference);

    AActor* OwnerActor = MeshComp ? MeshComp->GetOwner() : nullptr;
    if (OwnerActor == nullptr || !OwnerActor->HasAuthority())
    {
        return;
    }

    if (UDMCombatComponent* Combat = OwnerActor->FindComponentByClass<UDMCombatComponent>())
    {
        Combat->HandleAttackHitNotify();
    }
}
```

Notify는 서버에서만 CombatComponent에 전달하고, CombatComponent는 Notify가 도착한 시점에 다시 검증한다.

- 공격자가 아직 살아 있는가
- ActionState가 여전히 Attack인가. Montage가 중단된 뒤 늦게 들어온 Notify를 걸러낸다.
- 이번 공격 Sequence의 Notify를 이미 처리했는가. Montage에 Notify가 실수로 두 개 들어가도 판정은 한 번만 일어난다.

발소리 Notify는 반대로 각 머신에서 그대로 실행해도 된다. 게임 결과에 영향을 주지 않는 연출이기 때문이다.

## 정리

- Notify는 애니메이션을 재생하는 모든 머신에서 실행된다.
- 게임 결과에 영향을 주는 Notify는 서버에서만 처리하고, 도착 시점의 상태를 다시 검증한다.
- 연출용 Notify는 각 머신에서 실행해도 된다.

## 관련 문서

- [Montage 종료 이벤트와 Branching Point](../2026-10-07/Montage%20종료%20이벤트와%20Branching%20Point.md)
- [Client-Server Architecture와 서버 권한](../../../07/TIL/2026-07-14/Client-Server%20Architecture와%20서버%20권한.md)
- [Line Trace와 Sweep과 Overlap](../2026-10-09/Line%20Trace와%20Sweep과%20Overlap.md)

## 참고 자료

- [Epic Games - Animation Notifications](https://dev.epicgames.com/documentation/en-us/unreal-engine/animation-notifies-in-unreal-engine)
