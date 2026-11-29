# 재접속 기반 Delegate Regression Test

## 연결되는 개념

`Delegate 등록/해제 Lifecycle`에서 Binding은 단순히 `BeginPlay → EndPlay` 규칙이 아니라 **Event Source와 Subscriber의 Lifetime 관계**를 기준으로 설계해야 한다고 정리했다.

여기서는 재접속을 반복해도 Callback 호출 횟수가 증가하지 않는지 검증하는 **Regression Test 설계**를 정리했다.

중요한 점:

> 재접속 1~5회 측정값과 수정 전후 로그는 아직 기록하지 않았다.

따라서 아래 표의 실제 결과는 임의로 작성하지 않고 **실측 후 채워야 할 항목**으로 남긴다.

## 재접속이 언제 Delegate 중복 문제를 잘 드러내는가

기존에는:

```text
재접속
→ BeginPlay 다시 호출
→ Binding 누적
```

이라고 일반화했지만, 이것은 **Delegate Source가 Subscriber보다 오래 살아 있는 경우**에 특히 의미가 있다.

예:

```text
Engine / GameInstance
└─ 장수명 Delegate Source

Level Actor / Widget / Connection Handler
└─ 접속마다 새로 만들어지는 Subscriber
```

이 구조에서 이전 Subscriber가 자신의 Binding을 정상적으로 정리하지 않았거나, 같은 장수명 Subscriber가 재접속마다 다시 Binding하면 중복 호출 가능성이 생긴다.

반대로:

```text
Delegate Source와 Subscriber가
둘 다 레벨 전환 때 함께 파괴
```

된다면 이전 Invocation List 자체가 사라질 수 있으므로 재접속 횟수만으로 Binding이 누적된다고 단정할 수 없다.

따라서 Regression Test 전에 먼저 확인한다.

```text
Event Source Lifetime
Subscriber Lifetime
Bind 시점
Unbind 시점
```

## 테스트 목적

검증할 불변식:

```text
재접속 횟수와 상관없이
하나의 Event Broadcast에 대해
의도한 Callback은 정확히 1회 실행된다.
```

측정해야 하는 로그는 세 종류다.

```text
Bind Count
Broadcast Count
Callback Count
```

Callback이 두 번 호출되었다고 바로 "`Binding 중복`"으로 확정하지 않는다.

```text
Broadcast 자체가 2번?
        vs
Binding이 2개?
```

를 분리해야 한다.

## 테스트용 로그

### Binding

```cpp
UE_LOG(
    LogTemp,
    Warning,
    TEXT("[DelegateTest] Bind Handler")
);
```

### Broadcast

```cpp
UE_LOG(
    LogTemp,
    Warning,
    TEXT("[DelegateTest] Broadcast NetworkFailure")
);
```

### Callback

```cpp
void UMyGameInstance::HandleNetworkFailure(...)
{
    ++NetworkFailureCallbackCount;

    UE_LOG(
        LogTemp,
        Warning,
        TEXT("[DelegateTest] Callback Count=%d"),
        NetworkFailureCallbackCount
    );
}
```

필요하면 Object Name도 함께 남긴다.

```cpp
TEXT("Object=%s"),
*GetNameSafe(this)
```

이를 통해 "`같은 Object가 중복 Binding됐는지`"와 "`새 Object가 여러 개 살아 있는지`"를 구분할 수 있다.

## 재현 절차

```text
1. Host + Client 실행
        ↓
2. 정상 접속 확인
        ↓
3. Delegate Binding 로그 확인
        ↓
4. Host 종료 또는 Disconnect 조건 발생
        ↓
5. Callback Count 확인
        ↓
6. Lobby / 안전한 상태 복귀
        ↓
7. 동일 Host 또는 새 Host에 재접속
        ↓
8. 1~5회 반복
        ↓
9. 각 회차별 Bind / Broadcast / Callback 수 기록
```

Host 종료를 실제 Process 종료로 테스트한다면 One-process PIE 외에 Multi-process Test도 수행한다.

## 실측 결과표

### 합격 기준

하나의 Network Failure Event를 의도적으로 한 번 발생시켰다면:

```text
Expected Broadcast = 1
Expected Callback = 1
```

이다.

콜백 카운터가 누적된다면 회차 시작값을 저장하고 종료값에서 빼서 비교한다. 로그는 PIE 인스턴스와 구독 대상을 구분하고 Broadcast 수와 Callback 증가량을 따로 기록한다.

### 결과

| 재접속 횟수 | 예상 Callback | 수정 전 실제 | 수정 후 실제 | 판정 |
|---:|---:|---:|---:|---|
| 1 | 1 | **미측정** | **미측정** | 실측 필요 |
| 2 | 1 | **미측정** | **미측정** | 실측 필요 |
| 3 | 1 | **미측정** | **미측정** | 실측 필요 |
| 4 | 1 | **미측정** | **미측정** | 실측 필요 |
| 5 | 1 | **미측정** | **미측정** | 실측 필요 |

결과표를 실제 측정값으로 채우기 전에는 다음처럼 구분해 둔다.

```text
"재접속 5회에서도 중복 호출이 없었다"
```

라고 주장하지 않는다.

## 문제가 발견됐을 때 원인 좁히기

예:

```text
재접속 3회
Callback 3회
```

가 나왔다고 가정하더라도 바로 원인을 확정하지 않는다.

### Step 1. Broadcast Count 확인

```text
Broadcast = 3
Callback = 3
```

이면 Delegate Binding이 아니라 Event Source가 세 번 발생했을 수 있다.

### Step 2. Bind Count 확인

```text
Broadcast = 1
Bind = 3
Callback = 3
```

이면 중복 Binding 가능성이 높다.

### Step 3. Object Identity 확인

```text
Bind Object=A
Bind Object=A
Bind Object=A
```

→ 같은 Subscriber의 중복 Binding 가능성

```text
Bind Object=A
Bind Object=B
Bind Object=C
```

→ 이전 Subscriber Instance가 예상보다 오래 살아 있거나 Source Lifetime과 해제 관계 검토 필요

### Step 4. Unbind 로그 확인

```text
Bind
→ Disconnect
→ Unbind 없음
```

이면 Subscription Lifetime을 다시 확인한다.

## 수정 후보

원인에 따라 해결 방법이 달라진다.

```text
정확한 한 Native Binding 제거
→ Remove(FDelegateHandle)

한 Object의 모든 Native Binding 제거
→ RemoveAll(Object)

Dynamic Binding
→ RemoveDynamic

잘못된 Widget Lifecycle
→ NativeConstruct/NativeDestruct 또는 NativeOnInitialized 재검토

GameInstance/Engine 장수명 Delegate
→ Init/Shutdown Binding Pair 확인
```

`AddUniqueDynamic()`처럼 중복 추가만 막는 API를 사용할 수 있는 경우도 있지만, **왜 Bind 경로가 반복 실행됐는지**를 먼저 확인한다.

## 테스트 결과를 남길 때

실측 후에는 다음 흐름으로 완성한다.

```text
문제
재접속 후 Disconnect Callback 중복 발생

        ↓

관찰
Reconnect 횟수 증가에 따라 Callback 횟수 증가

        ↓

원인 좁히기
Broadcast Count = 1
Bind Count = N
→ 중복 Binding 확인

        ↓

수정
Subscription Lifecycle / Remove 방식 수정

        ↓

회귀 테스트
Reconnect 1~5회
→ Callback 항상 1회

        ↓

재사용 가능한 지식
장수명 Event Source에 Binding할 때
Subscriber Lifetime을 명시적으로 관리한다.
```

여기까지는 재접속 테스트를 위한 방법 정리다. 실제 수정 전후 수치는 아직 없다.

## 정리

- 재접속은 장수명 Delegate Source와 반복 생성/재사용 Subscriber 사이의 Lifetime 오류를 드러내는 좋은 Regression Scenario다.
- Callback 중복이 보이면 `Bind / Broadcast / Callback` 횟수를 따로 측정해야 한다.
- 재접속 횟수만으로 Delegate가 누적된다고 일반화하지 않고 Source/Subscriber Lifetime을 먼저 확인한다.
- 재접속 1~5회의 실측 결과는 아직 없다. 아래 테스트 절차와 구분해 둔다.

## 추가로 확인할 내용

- 재접속 1~5회 수정 전 수치 측정
- 수정 적용
- 동일 조건 수정 후 수치 측정
