# Blueprint Delay → C++ Timer

## 공부하게 된 이유

Blueprint의 `Delay` 노드를 C++로 옮기면서 "Blueprint Delay = FTimerManager"라고 1:1 대응시켰다가, Epic API 기준 `Delay`는 **Latent Action**이고 `FTimerManager`는 **Callback을 시간 기반으로 등록/관리하는 별도 시스템**이라는 것을 확인했다.

## 개념과 원리

Blueprint `Delay`(`UKismetSystemLibrary::Delay`)는 `Latent`/`WorldContext`/`LatentInfo` Metadata를 가진 Latent Action이다. Blueprint VM의 실행 흐름을 Latent Action Manager에 등록하고, 지정 시간이 지난 뒤 그 실행 흐름을 재개하는 구조다. "Delay 내부가 반드시 `FTimerManager`를 쓴다"고 단정할 근거는 없다 — Latency라는 상위 동작 개념과 특정 구현을 동일시하면 안 된다.

C++의 `FTimerManager`는 다른 모델이다.

```cpp
GetWorldTimerManager().SetTimer(RespawnTimerHandle, this, &AMyCharacter::HandleRespawn, 2.0f, false);
```

```text
현재 함수 → Timer 등록 → 현재 함수는 계속 종료 → World Tick 진행 → 조건 만족 → Callback 호출
```

C++ 함수가 2초간 멈춰있다가 같은 Stack Frame에서 이어지는 것이 아니라, 등록만 해두고 함수는 즉시 반환된다.

두 방식 모두 `Sleep()`처럼 Game Thread를 Blocking하지 않는다는 공통점(Non-blocking Delay)은 있지만, "실행 흐름 자체를 잠시 중단/재개"(Delay)와 "특정 콜백을 시간 기반으로 등록·관리"(Timer)는 설계 의미가 다르다.

## 코드 예시

```cpp
// C++ Timer는 Handle로 상태를 제어할 수 있다는 점이 Blueprint Delay와 다르다
GetWorldTimerManager().SetTimer(CooldownHandle, this, &AWeapon::OnCooldownEnd, 3.0f, false);

// 별도 이벤트에서 취소할 때 호출. 등록 직후 바로 호출하면 콜백은 실행되지 않는다
GetWorldTimerManager().ClearTimer(CooldownHandle);
```

Blueprint Delay 쪽에서 "재호출"이 어떻게 처리되는지도 함께 봐야 한다.

```text
일반 Delay
→ 같은 Latent Action이 이미 Countdown 중이면 재호출이 무시될 수 있음

RetriggerableDelay
→ 재호출 시 Countdown을 Reset
```

## 언제 사용하는가

### Timer를 선택하는 경우
리스폰, Cooldown 종료, 반복 상태 체크처럼 "실행할 함수가 명확하고 Timer 상태를 코드에서 제어(취소/재시작/남은 시간 조회)해야 하는" 경우.

### Delay(또는 Blueprint 유지)가 더 단순한 경우
Animation → Delay → Effect처럼 Graph Flow 표현 자체가 목적이고 C++ 쪽 상태 관리 기능이 필요 없는 연출용 로직.

판단 기준은 "Blueprint Delay를 무조건 Timer로 교체"가 아니라 "C++로 옮긴 이 로직에 시간 기반 콜백 제어가 실제로 필요한가"이다.

### 재호출 동작까지 비교해야 하는 경우
일반 `Delay`는 같은 Latent Action이 이미 Countdown 중일 때 재호출되면 무시될 수 있고, `RetriggerableDelay`는 재호출 시 Countdown을 Reset한다. Timer는 같은 Handle로 다시 `SetTimer`하면 기존 Timer를 Clear하고 새 Timer로 교체한다. "Delay를 SetTimer로 바꿨으니 동일 동작"이라고 가정하면 안 되고, 재호출 시 정책이 같은지 별도로 확인해야 한다.

## 변환 시 확인할 체크리스트

Blueprint Delay를 C++ Timer로 옮길 때는 다음을 하나씩 확인해야 원래 동작을 보존할 수 있다.

```text
1. Delay가 한 번만 실행되는가?
2. 같은 Event가 Delay 중 다시 호출될 수 있는가?
3. 재호출을 무시해야 하는가, Countdown을 Reset해야 하는가?
4. 별도 Timer를 여러 개 허용해야 하는가?
5. 취소가 필요한가? 남은 시간을 조회해야 하는가?
```

## 주의할 점

- `Delay` 내부 구현이 `FTimerManager`라고 단정하는 것 — 공식 문서는 Latent Action이라고만 설명한다.
- 지연 실행이 필요하다고 `Sleep()`으로 Game Thread를 막는 것 — Frame Update/Input 처리에 영향을 준다.
- Blueprint `Delay`를 Timer로 옮기면서 재호출 시 무시/Reset 정책 차이를 확인하지 않는 것.

## 정리

Blueprint `Delay`는 Latent Action이고 C++ `FTimerManager`는 별도의 Callback Registration 시스템이며, 겉보기엔 둘 다 "나중에 실행"이지만 1:1 동일 구현이 아니다. C++로 옮길 때는 Timer 상태 제어(취소/재시작/조회)가 실제로 필요한지, 그리고 재호출 시 정책이 같은지를 기준으로 선택한다.

## 관련 문서

- [Unreal Timer System](Unreal%20Timer%20System.md)
- [이벤트와 함수의 차이](../../../07/TIL/2026-07-31/이벤트와%20함수의%20차이.md)

## 참고 자료

- [Epic Games - Delay](https://dev.epicgames.com/documentation/unreal-engine/API/Runtime/Engine/Kismet/UKismetSystemLibrary/Delay)
