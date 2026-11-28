# AddUObject와 FDelegateHandle

## 궁금했던 점

"Handle이 없으면 Clear()밖에 방법이 없다"고 이해했다가, Native Multicast Delegate가 `Remove(Handle)`, `RemoveAll(Object)`, `Clear()`처럼 서로 다른 제거 범위를 제공한다는 것을 확인했다.

## 개념과 동작 방식

```cpp
DECLARE_MULTICAST_DELEGATE(FOnCharacterDied);
FOnCharacterDied OnCharacterDied;

FDelegateHandle CharacterDiedHandle =
    OnCharacterDied.AddUObject(this, &AMyGameMode::HandleCharacterDied);
```

`AddUObject()`는 Native Multicast Delegate에 UObject Member Function을 등록하는 방식이다. Epic 공식 문서에 따르면 UObject Delegate는 대상 Object에 **Weak Reference**를 유지한다 — 즉 이 Binding 자체가 그 UObject를 Strong Reference로 붙잡아 GC Lifetime을 연장하지 않는다. 대상 UObject가 만료되면 `Broadcast()`는 그 만료된 객체를 제외하고 호출한다.

등록 시 반환되는 `FDelegateHandle`은 Multicast Delegate 안의 여러 Binding 중 **그 Binding Entry 하나만 다시 정확히 지칭하는 식별자**다. "Delegate를 해제할 수 있게 해주는 유일한 수단"이 아니라 "특정 Entry 하나를 정확히 골라내는 식별자"로 이해하는 것이 정확하다.

## 코드 예시

```cpp
// 같은 객체가 여러 Callback을 등록한 경우, 그중 하나만 제거
DamageHandle = Event.AddUObject(this, &AMyActor::HandleDamage);
DeathHandle  = Event.AddUObject(this, &AMyActor::HandleDeath);

Event.Remove(DamageHandle); // DamageHandle이 가리키는 Binding 하나만 제거

// this가 등록한 모든 Binding을 한 번에 제거
OnCharacterDied.RemoveAll(this);

// Delegate의 Invocation List 전체 제거
OnCharacterDied.Clear();
```

## 언제 사용하는가

### Remove(Handle)을 쓰는 경우
같은 Object가 이 Delegate에 여러 Callback을 등록했고, 그중 하나만 선택적으로 제거해야 할 때. Handle이 정확히 그 Entry 하나만 가리키므로 다른 Binding에 영향을 주지 않는다.

### RemoveAll(Object)를 쓰는 경우
Handle을 따로 보관하지 않았더라도, 특정 Object가 등록한 모든 Binding을 한 번에 정리하고 싶을 때. 다만 Object Pointer에 연결되지 않은 Raw Delegate Binding(예: 순수 Lambda, 정적 함수)은 `RemoveAll()`로 제거되지 않는다는 점에 주의한다.

### Clear()를 쓰는 경우
이 Delegate를 소유한 객체가 "모든 Listener를 리셋해야 한다"는 명확한 책임을 가질 때만 사용한다. 한 Listener가 다른 Listener들의 Binding까지 지우기 위해 `Clear()`를 호출하는 것은 책임 범위가 지나치게 넓다 — 보통 구독자는 자신의 Binding만 정리해야 하므로 `Remove(Handle)` 또는 `RemoveAll(this)`가 더 적절하다.

| API | 제거 범위 | 필요한 정보 |
|---|---|---|
| `Remove(Handle)` | 정확한 Binding 하나 | `FDelegateHandle` |
| `RemoveAll(Object)` | 해당 Object에 묶인 Binding 전부 | Object Pointer |
| `Clear()` | Delegate의 모든 Binding | 없음 |

### Handle을 명시적으로 보관할 가치가 있는 경우
같은 Object가 여러 Binding을 가지면서 그중 하나만 제거해야 할 때, 등록과 제거 시점이 코드 상 멀리 떨어져 있을 때, 다른 Object의 Binding은 절대 건드리면 안 될 때, Runtime에 기존 Handler만 제거하고 새 Handler로 교체해야 할 때.

### Weak Binding과 명시적 Unbind를 구분하는 경우
`AddUObject`가 대상을 Weak Reference로 추적하기 때문에 만료된 객체를 향한 `Broadcast()`가 자동으로 걸러지긴 하지만, 이것이 "Unbind를 안 해도 항상 안전하다"는 뜻은 아니다. 객체가 살아있지만 더 이상 이 이벤트에 반응하면 안 되는 상태, 불필요한 Binding Entry 누적 방지, 중복 Binding 예방처럼 **의미적 Lifetime 관리**가 필요한 경우에는 여전히 명시적 Unbind를 설계해야 한다.

## 헷갈리기 쉬운 부분

- Handle을 저장하지 않았으니 이 Delegate에서 특정 Binding을 절대 제거할 수 없다고 단정하는 것 — `RemoveAll(Object)`라는 대안이 있다.
- `AddUObject`의 Weak Reference 추적을 근거로 Unbind가 전혀 필요 없다고 가정하는 것.
- Listener 하나가 다른 구독자의 Binding까지 지우려고 `Clear()`를 호출하는 것.
- 순수 Lambda나 정적 함수로 등록된 Binding에 `RemoveAll(Object)`를 기대하는 것 — Object Pointer에 연결된 Binding만 대상이다.

## 정리

`AddUObject()`는 UObject를 Weak Reference로 추적하는 Native Delegate Binding 방식이며, `FDelegateHandle`은 여러 Binding 중 하나를 정확히 지칭하는 식별자다. Handle이 없어도 `RemoveAll(Object)`로 Object 단위 제거가 가능하므로, 제거 범위(Entry 하나 / Object 전체 / Delegate 전체)에 맞는 API를 고르는 것이 핵심이며, Weak Binding의 안전성과 Subscription Lifecycle을 명시적으로 관리하는 것은 별개의 문제다.

## 관련 문서

- [Unreal Delegate의 기본 구조](../../../07/TIL/2026-07-31/Unreal%20Delegate%EC%9D%98%20%EA%B8%B0%EB%B3%B8%20%EA%B5%AC%EC%A1%B0.md)
- [AddDynamic과 Dynamic Delegate](../2026-08-03/AddDynamic과%20Dynamic%20Delegate.md)

## 참고 자료

- https://dev.epicgames.com/documentation/en-us/unreal-engine/multicast-delegates-in-unreal-engine
