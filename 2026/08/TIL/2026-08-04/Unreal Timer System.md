# Unreal Timer System: FTimerManager / FTimerHandle / FTimerDelegate / One-shot / Repeating

## 공부하게 된 이유

`SetTimer`의 Handle, Rate, bLoop, FirstDelay를 각각 따로 외우다가, 이것들이 "누가 Timer를 관리하는가(Manager) / 어떤 Timer인지 식별하는가(Handle) / 무엇을 실행할 것인가(Delegate) / 언제 몇 번 실행하는가(One-shot·Repeating·FirstDelay)"라는 하나의 그림으로 연결된다는 것을 정리했다.

## 개념과 원리

Timer System은 세 요소의 책임으로 나뉜다.

```text
FTimerManager  = Timer를 등록/갱신/조회/취소하는 관리자
FTimerHandle   = 특정 Timer Entry를 다시 지칭하는 식별자
FTimerDelegate = Timer가 만료됐을 때 실행할 Callback
```

`FTimerManager`는 Actor에서 `GetWorldTimerManager()` 또는 `GetWorld()->GetTimerManager()`로 접근한다. World 단위 Timer Manager 외에 `UGameInstance::GetTimerManager()`를 통한 Global Timer Manager도 있으므로, "TimerManager는 무조건 World마다 하나뿐"이라고 단순화하지 않는다. 일반 Gameplay Actor 로직에서는 보통 해당 World의 Timer Manager를 쓴다.

```cpp
GetWorldTimerManager().SetTimer(
    RespawnTimerHandle, this, &AMyCharacter::HandleRespawn, 3.0f, false
);
```

`SetTimer`의 Parameter 의미:

```text
Handle      → 이 Timer를 식별
Object+Function → 실행 대상
Rate        → 발동 간격
bLoop       → 반복 여부 (false=One-shot, true=Repeating)
FirstDelay  → 첫 발동까지의 별도 지연 (생략/음수면 Rate 사용)
```

## 코드 예시

### One-shot과 Repeating

```cpp
// One-shot: Rate=3초, Loop=false → 한 번 발동 후 완료
GetWorldTimerManager().SetTimer(RespawnHandle, this, &AMyCharacter::Respawn, 3.0f, false);

// Repeating: Rate=1초, Loop=true → 첫 실행 후 1초 간격으로 반복
GetWorldTimerManager().SetTimer(RegenHandle, this, &AMyCharacter::Regenerate, 1.0f, true);

// FirstDelay: 2초 후 첫 실행, 이후 1초 Rate로 반복
GetWorldTimerManager().SetTimer(Handle, this, &AMyActor::Check, 1.0f, true, 2.0f);
```

`FirstDelay = 0`을 "함수 호출 도중 동기적으로 즉시 실행"이라고 이해하면 안 된다. Timer Callback은 여전히 `FTimerManager`의 Tick 처리로 실행되는 Scheduling 대상이다. 정말 지금 즉시 실행이 필요하면 직접 함수를 호출하고 나서 Timer를 등록한다.

```cpp
HandleTimer(); // 지금 즉시
GetWorldTimerManager().SetTimer(Handle, this, &AMyActor::HandleTimer, 1.0f, true);
```

정확히 "다음 Tick"에 실행하고 싶다면 별도 API가 있다.

```cpp
GetWorldTimerManager().SetTimerForNextTick(this, &AMyActor::HandleNextTick);
```

또한 Epic `SetTimer` 문서는 `Rate <= 0.f`를 "기존 Timer를 Clear하는 것과 동일"하다고 명시한다. 즉 `Rate=0`을 "즉시 실행" 용도로 쓰면 안 되며, 동기 실행이 필요하면 직접 호출하고, 다음 틱에 예약하려면 `SetTimerForNextTick()`을 쓴다.

### FTimerDelegate와 다른 Callable 형태

```cpp
// 매개변수 없는 Member Function은 직접 Binding
GetWorldTimerManager().SetTimer(TimerHandle, this, &AMyActor::HandleTimer, 2.0f, false);

// 매개변수가 있으면 FTimerDelegate로 감싼다
FTimerDelegate Delegate;
Delegate.BindUObject(this, &AMyActor::HandleDamage, 10.0f);
GetWorldTimerManager().SetTimer(TimerHandle, Delegate, 2.0f, false);

// Lambda / TFunction<void(void)>을 직접 받는 Overload도 있다
GetWorldTimerManager().SetTimer(TimerHandle, [this]() { HandleTimer(); }, 2.0f, false);
```

"매개변수가 있으면 반드시 Lambda + FTimerDelegate"로 제한해서 외울 필요는 없다. 필요한 Callable 형태에 맞는 Overload를 고르면 된다. 다만 Lambda Capture(`[this]`)는 별도의 Lifetime 문제를 가진다 — Object + Member Function 형태의 Timer는 대상 UObject가 만료되기 전에 Destroy되면 Timer가 자동 Cancel되고 Function이 호출되지 않지만, 임의의 Lambda Capture가 항상 같은 안전장치를 갖는 것은 아니므로 Object-bound Timer와 Lambda Capture Timer의 Lifetime 특성을 동일하게 가정하지 않는다.

## 언제 사용하는가

### Handle을 반드시 보관해야 하는 경우
같은 Object가 여러 Timer를 등록해서 그중 하나만 선택적으로 제어(Pause/Query/Clear)해야 할 때, 또는 등록과 제거 시점이 코드 상 멀리 떨어져 있을 때. Handle은 "Timer를 취소하기 위한 값"이라기보다 "특정 Timer Entry를 정확히 조회·제어하기 위한 식별자"로 이해하는 것이 정확하다.

```cpp
// 활성 타이머에서 남은 시간을 먼저 읽는다.
const float Remaining = GetWorldTimerManager().GetTimerRemaining(RespawnTimerHandle);
// 일시정지가 필요할 때
GetWorldTimerManager().PauseTimer(RespawnTimerHandle);
// 이후 취소가 필요할 때. 이 호출 뒤 같은 타이머를 조회하거나 Pause할 수 없다.
GetWorldTimerManager().ClearTimer(RespawnTimerHandle);
```

### Handle 없이도 취소할 수 있는 경우
`ClearAllTimersForObject(this)`는 해당 Object의 Function에 Binding된 Timer를 전부 Clear한다. "Handle이 없으면 어떤 Timer도 절대 취소할 수 없다"는 부정확한 설명이며, 정확히는 "특정 Timer 하나만 Pause/Resume/Query/Clear하려면 Handle이 가장 명확한 수단"이라는 것이다.

### 같은 Handle로 다시 SetTimer하는 경우
Countdown 중 같은 Handle로 `SetTimer()`를 다시 호출하면 별도 Timer가 추가되는 것이 아니라 기존 Timer가 Clear되고 새 Timer로 교체된다. Cooldown Reset, Debounce 같은 기능에서 이 차이가 중요하다.

### Repeating Timer를 언제 Clear해야 하는가
Timer가 호출할 Object가 Destroy되면 Timer는 자동으로 Cancel된다. 그래도 명시적 `ClearTimer`가 필요한 경우는 따로 있다 — Actor는 살아있지만 그 기능만 종료해야 할 때, State 전환으로 더 이상 실행하면 안 될 때, 같은 Object의 다른 Timer와 구분해서 관리해야 할 때. 즉 Timer Cleanup은 단순 메모리 안전보다 **Gameplay 상태 관리**가 핵심 이유다.

### Timer 상태를 Gameplay와 연결하는 경우
```cpp
IsTimerActive(Handle); IsTimerPaused(Handle); IsTimerPending(Handle);
TimerExists(Handle); GetTimerRemaining(Handle); GetTimerElapsed(Handle);
```
Skill Cooldown의 남은 시간 UI, Respawn Active 여부 확인, 반복 체크의 Pause/Resume처럼 Timer를 단순 "몇 초 뒤 함수 호출"이 아니라 Gameplay State 자체와 연결할 수 있다.

## 주의할 점

- `FirstDelay=0`을 일반 함수 호출처럼 지금 동기적으로 실행된다고 가정하는 것 — 여전히 Timer Tick을 거친다.
- `Rate=0`을 즉시 실행 용도로 쓰는 것 — 이는 Timer Clear와 동일하게 취급된다. 즉시/다음 Frame 실행은 `SetTimerForNextTick()`으로 표현한다.
- Handle을 저장하지 않았다고 해서 해당 Timer를 절대 취소할 수 없다고 단정하는 것 — `ClearAllTimersForObject`가 있다.
- Repeating Timer를 "EndPlay에서만 Clear해야 한다"는 단일 규칙으로 묶는 것 — Object Destroy 시 자동 취소, State 전환 시 명시적 Clear 등 상황이 다르다.
- Object-bound Timer와 임의 Lambda Capture Timer의 Lifetime 안전성을 동일하게 가정하는 것.
- 같은 Handle 재등록이 "별도 Timer 추가"라고 착각하는 것 — 실제로는 기존 Timer가 교체된다.

## 정리

`FTimerManager`가 관리하고, `FTimerHandle`이 특정 Timer를 식별하며, `FTimerDelegate`(또는 다른 Callable Overload)가 실행 내용을 담는다는 세 축으로 이해하면 된다. `bLoop`은 One-shot/Repeating을, `FirstDelay`는 첫 실행 지연을 결정하지만 어느 쪽도 "동기적 즉시 실행"을 의미하지 않으며, 같은 Handle 재사용은 기존 Timer를 교체한다는 것이 Cooldown류 로직에서 가장 중요한 포인트다.

## 관련 문서

- [Blueprint Delay → C++ Timer](Blueprint%20Delay%20to%20C++%20Timer.md)

## 참고 자료

- [Epic Games - gameplay timers in unreal engine](https://dev.epicgames.com/documentation/unreal-engine/gameplay-timers-in-unreal-engine)
- [Epic Games - SetTimer](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/FTimerManager/SetTimer)
