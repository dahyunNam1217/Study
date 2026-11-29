# Montage Section

## 공부하게 된 이유

[Animation Montage](../2026-10-02/Animation%20Montage.md)를 정리한 뒤, 연속 공격을 Montage 여러 개로 나눌지 한 Montage 안에서 구간으로 나눌지 정리했다.

## 개념과 원리

Section은 Montage 안에 이름을 붙인 구간이다. 기본적으로 Section은 순서대로 이어지지만, Montage 에디터나 코드에서 다음 Section을 지정할 수 있다.

```cpp
// 즉시 이동하고 싶을 때
AnimInstance->Montage_JumpToSection(TEXT("Attack2"), AttackMontage);

// 위 호출과 별개의 예: Attack1의 다음 연결을 Attack2로 설정
AnimInstance->Montage_SetNextSection(TEXT("Attack1"), TEXT("Attack2"), AttackMontage);
```

| 함수 | 동작 |
|---|---|
| `Montage_JumpToSection` | 지금 바로 해당 Section으로 이동 |
| `Montage_SetNextSection` | 첫 인자로 지정한 Section의 다음 연결을 둘째 인자로 설정 |

콤보는 `Attack1`, `Attack2`, `Attack3`을 Section으로 두고, 입력 허용 구간에 입력이 들어오면 다음 Section을 지정하는 방식으로 만든다. 입력 허용 구간은 [AnimNotifyState](../2026-10-02/AnimNotify.md)로 표시한다.

## 주의할 점

- Section 이름은 `FName`이므로 오타가 나도 컴파일 오류가 없다. 이름은 상수로 모아 둔다.
- Section을 지정했다고 전환이 자연스러운 것은 아니다. 앞뒤 포즈가 맞는지는 원본 애니메이션과 블렌드 설정에 달려 있다.

## 정리

- Section은 Montage 안의 이름 붙은 구간이고, 즉시 이동과 다음 구간 지정 두 가지로 제어한다.
- 콤보는 Section과 입력 허용 구간 Notify를 조합해 만든다.

## 관련 문서

- [Montage 종료 이벤트와 Branching Point](../2026-10-07/Montage%20종료%20이벤트와%20Branching%20Point.md)
- [FString FName FText 비교](../../../09/TIL/2026-09-15/FString%20FName%20FText%20비교.md)
