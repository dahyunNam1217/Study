# Scope와 접근 제어

## 궁금했던 점

Scope, Lifetime, Storage Duration, Linkage, Access Control을 모두 "접근 가능한 범위"라는 하나의 개념으로 뭉쳐서 이해하고 있다가, 서로 다른 질문에 답하는 별개의 개념이라는 것을 확인하며 정리했다.

## 개념과 동작 방식

다섯 개념은 서로 관련은 있지만 답하는 질문이 다르다.

| 개념 | 질문 |
|---|---|
| Scope | 이 이름을 현재 코드 위치에서 찾을 수 있는가? |
| Lifetime | 이 Object는 지금 실제로 살아 있는가? |
| Storage Duration | 이 Object의 Storage는 얼마나 유지되는가? |
| Linkage | 다른 Scope/Translation Unit의 선언이 같은 Entity를 가리킬 수 있는가? |
| Access Control | 이 코드가 Class Member에 접근할 권한이 있는가? |

Scope와 Lifetime은 종종 같이 끝나는 것처럼 보이지만(Block 종료 시 Local Variable 소멸) 항상 같지는 않다. 블록 지역 `static`의 이름은 블록 범위에 있다. 저장 기간은 프로그램 전체지만, 동적 초기화는 선언에 처음 도달할 때 이루어지고 초기화된 객체는 정상 종료 때 소멸한다. 반대로 Pointer/Reference 이름이 남아 있어도 대상 Lifetime이 이미 끝난 Dangling 상태일 수 있다.

Linkage는 Scope와 별개다. Namespace Scope에 있는 `static` 변수는 Internal Linkage를 가져 다른 Translation Unit에서 같은 Entity로 참조할 수 없다. "Global Variable = 어디서든 접근 가능"이라는 설명은 Scope/Linkage를 생략한 과도한 단순화다.

## 코드 예시

```cpp
int* Ptr = nullptr;
{
    static int Value = 10; // 이름의 Scope는 이 블록 안
    Ptr = &Value;
}
// Value라는 이름은 여기서 못 씀. 하지만 static Object는 계속 살아 있음(Lifetime 유지)
```

```cpp
class FPlayer
{
public:
    int32 GetHP() const { return HP; }
    void ApplyDamage(int32 Amount) { HP = FMath::Max(0, HP - Amount); }
private:
    int32 HP = 100;
};
```

## 언제 사용하는가

### private + 행동 API로 Encapsulation
Encapsulation의 목적은 무조건 `SetHP()`를 만드는 게 아니라, `Player.HP -= 10` 같은 임의 조작을 막고 `ApplyDamage()`처럼 게임 도메인에 맞는 의미 있는 행동으로 상태 변경 규칙을 한 곳에 모으는 것이다.

### protected를 열기 전에 확인할 것
`protected int32 HP;`로 열면 모든 Derived Class가 상태를 직접 바꿀 수 있다. Derived가 정말 내부 구현을 알아야 하는지 검토하고, 필요하면 `private` + `protected` Accessor(`GetHPInternal()` 등)로 좁힌다.

### UPROPERTY Specifier와 C++ Access Control 구분

```cpp
private:
UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta=(AllowPrivateAccess="true"))
float MaxHealth = 100.0f;
```

`private`은 C++ Access Control, `EditDefaultsOnly`/`BlueprintReadOnly`는 Editor/Blueprint 노출 정책으로 서로 다른 축이다. `UPROPERTY(BlueprintReadOnly)`가 곧 `public`을 의미하지 않는다.

## 관련 개념까지 함께 볼 때

Storage Duration은 Scope와 다른 언어 속성이다. Local Variable은 보통 automatic storage duration을 가져 Block 종료 시 소멸하지만, `static`이 붙으면 이름의 Scope는 그대로여도 storage duration은 프로그램 종료까지 유지되는 static이 된다. 동적 할당(`new`)은 명시적인 Lifetime/Ownership 관리가 필요한 별도의 storage duration이며, Unreal UObject는 `new/delete` 모델이 아니라 별도의 생성·GC 모델을 쓰므로 이 예시를 UObject 생성법으로 그대로 옮기면 안 된다.

## 헷갈리기 쉬운 부분

- Scope 밖이라 이름이 안 보이는 것과 Object Lifetime이 끝난 것을 같은 문제로 착각하는 것.
- "Global"이라고 해서 Linkage까지 자동으로 External이라고 가정하는 것.
- 외부 코드가 멤버 이름(`Player.HP`)을 알고 있다는 것과 실제로 접근 가능한 것(`private` 여부)을 혼동하는 것.
- `UPROPERTY(BlueprintReadOnly)`를 C++ `public`과 같은 의미로 오해하는 것.

## 정리

Scope/Lifetime/Storage Duration/Linkage/Access Control은 서로 다른 질문에 답하는 별개의 언어 개념이며, 문제가 발생했을 때 이 질문들을 섞지 않고 하나씩 확인하면 원인을 더 빨리 좁힐 수 있다.

## 관련 문서

- [Pointer와 Reference](Pointer와%20Reference.md)

## 참고 자료

- https://en.cppreference.com/w/cpp/language/scope
- https://en.cppreference.com/w/cpp/language/storage_duration
