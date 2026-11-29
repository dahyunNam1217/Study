# AnimNotify

## 공부하게 된 이유

[Animation Montage](../2026-10-02/Animation%20Montage.md)에서 Montage가 시점을 알려주는 역할을 한다고 정리했다. 그 시점을 코드로 받는 방법이 AnimNotify다. 공격 판정을 Notify에 연결할 때 멀티플레이에서 무엇을 조심해야 하는지 함께 정리했다.

## Notify와 Notify State

| 종류 | 형태 | 예 |
|---|---|---|
| AnimNotify | 한 시점 | 발소리, 타격 순간, VFX 생성 |
| AnimNotifyState | 시작·Tick·종료가 있는 구간 | 무기 궤적 판정 구간, 입력 허용 구간 |

C++에서는 `UAnimNotify`를 상속하고 `Notify()`를 오버라이드한다.

## Notify가 로컬에서 실행되는 조건

Notify는 각 머신에서 해당 애니메이션이 평가되고 Notify의 실행 조건을 충족할 때 로컬로 호출된다. Sync Group에서의 역할, Notify 필터, 블렌드 가중치 등이 호출에 영향을 준다.

Dedicated Server에서 이 Notify를 서버 판정 시점으로 쓰려면, 화면에 렌더링되지 않는 서버의 Skeletal Mesh에서도 관련 애니메이션 또는 Montage를 진행하도록 메시 틱과 `VisibilityBasedAnimTickOption`을 설정하고, Notify의 **Trigger on Dedicated Server** 옵션도 확인해야 한다.

클라이언트에서도 평가·호출 조건을 충족하면 로컬 Notify가 발생할 수 있다. 아래 예제의 `HasAuthority()`는 콜백이 들어온 뒤 소유 Actor의 네트워크 권한을 검사한다. 서버가 생성한 복제 Actor를 전제로 권한 있는 서버 쪽에서만 판정을 전달한다. 서버의 콜백 도착 여부는 위의 애니메이션·Notify 조건에 달려 있다.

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

아래 예제에서 서버가 Notify를 받으면 CombatComponent로 전달한다. CombatComponent는 받은 시점에 다음 조건을 다시 확인한다.

- 공격자가 아직 살아 있는가
- ActionState가 여전히 Attack인가. Montage가 중단된 뒤 늦게 들어온 Notify를 걸러낸다.
- 이번 공격 Sequence의 Notify를 이미 처리했는가. Montage에 Notify가 실수로 두 개 들어가도 판정은 한 번만 일어난다.

발소리처럼 게임 결과에 영향을 주지 않는 연출은 각 클라이언트에서 수신한 로컬 Notify로 처리할 수 있다.

## 정리

- Notify는 애니메이션을 평가하고 실행 조건을 충족한 머신에서 로컬로 호출된다.
- 서버 판정에 Notify를 쓰려면 서버의 메시 틱과 Notify 실행 옵션을 확인한다. 콜백이 들어오면 Actor 권한과 게임플레이 상태를 검사한다.
- 연출용 Notify는 호출 조건을 충족한 클라이언트에서 로컬로 처리할 수 있다.

## 관련 문서

- [Montage 종료 이벤트와 Branching Point](../2026-10-07/Montage%20종료%20이벤트와%20Branching%20Point.md)
- [Client-Server Architecture와 서버 권한](../../../07/TIL/2026-07-14/Client-Server%20Architecture와%20서버%20권한.md)
- [Line Trace와 Sweep과 Overlap](../2026-10-09/Line%20Trace와%20Sweep과%20Overlap.md)

## 참고 자료

- [Epic Games - Animation Notifications](https://dev.epicgames.com/documentation/en-us/unreal-engine/animation-notifies-in-unreal-engine)
