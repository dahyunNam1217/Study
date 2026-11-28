# Blueprint를 C++로 변환하는 사고방식

## 학습 배경

Blueprint로 구현된 기능을 C++로 옮길 때 처음에는 노드를 하나씩 C++ 문법으로 대응시키면 된다고 생각하기 쉽다.

```text
Branch → if
ForEach → for
Custom Event → 함수?
Variable → 멤버 변수
```

하지만 실제 변환에서 더 중요한 문제는 **문법 대응이 아니라 원래 Blueprint가 어떤 책임을 가지고 있었는지 다시 해석하는 것**이다.

같은 Custom Event라도 실제 의미에 따라 C++에서는 일반 함수, RPC, Delegate를 Broadcast하는 함수, Blueprint에서 Override 가능한 Event 등 서로 다른 구조가 될 수 있다.

Blueprint를 C++로 옮기기 전에 확인할 기준을 네 가지로 나눴다.

```text
1. 이 로직의 책임은 무엇인가?
2. 누가 이 로직을 호출하는가?
3. 상태는 누가 소유하는가?
4. 네트워크 경계를 넘는가?
```

> 참고: Epic Games의 Blueprint/C++ 가이드도 Blueprint 기능을 기계적으로 전부 C++로 옮기는 방식보다, 복잡도·표현 방식·성능·팀 작업 방식에 따라 C++와 Blueprint의 역할을 나누는 방식을 설명한다.  
> https://dev.epicgames.com/documentation/unreal-engine/exposing-cplusplus-to-blueprints-visual-scripting-in-unreal-engine

## Node 번역보다 먼저 책임을 찾는다

다음 Blueprint를 본다고 가정한다.

```text
Event OnComponentBeginOverlap
        ↓
OtherActor 검사
        ↓
조건이 맞으면 상태 변경
        ↓
다른 객체에 알림
```

여기서 바로:

```text
Event → UFUNCTION
Branch → if
Set → =
```

으로 번역하기 전에 전체 그래프가 무엇을 담당하는지 먼저 구분해야 한다.

예를 들어 같은 그래프 안에서도 책임이 섞여 있을 수 있다.

```text
Overlap 감지       → Collision / Interaction 책임
상태 변경          → Gameplay State 책임
UI 갱신            → Presentation 책임
Server 요청        → Network 책임
```

이 네 책임이 하나의 Blueprint Graph에 이어져 있다고 해서 C++에서도 하나의 함수에 그대로 넣을 필요는 없다.

변환은 다음처럼 접근하는 것이 더 안전하다.

```text
Blueprint Graph
        ↓
실행 의도 분석
        ↓
책임별로 분리
        ↓
각 책임에 맞는 C++ 클래스/함수/API 선택
```

즉 변환은 **Graph를 C++ 문법으로 복사하는 작업이 아니라 책임 경계를 다시 세우는 Refactoring 과정**이다.

## 호출 주체를 먼저 확인한다

같은 "Event"처럼 보이는 노드도 누가 호출하는지에 따라 의미가 완전히 다르다.

### 엔진이 호출하는 Lifecycle Event

```text
BeginPlay
Tick
EndPlay
```

C++에서는 엔진이 제공하는 Virtual Function을 Override한다.

```cpp
virtual void BeginPlay() override;
```

```cpp
void AMyActor::BeginPlay()
{
    Super::BeginPlay();
}
```

### Delegate가 호출하는 Callback

예를 들어 `OnComponentBeginOverlap`은 Component의 Delegate에 함수를 Binding해서 반응할 수 있다.

```cpp
CollisionComponent->OnComponentBeginOverlap.AddDynamic(
    this,
    &AMyActor::HandleBeginOverlap
);
```

```cpp
UFUNCTION()
void HandleBeginOverlap(
    UPrimitiveComponent* OverlappedComponent,
    AActor* OtherActor,
    UPrimitiveComponent* OtherComp,
    int32 OtherBodyIndex,
    bool bFromSweep,
    const FHitResult& SweepResult
);
```

여기서는 "`Event니까 Delegate로 바꾼다`"가 아니라:

```text
Engine/Component Delegate가 이벤트를 발생시킨다.
→ 내 함수는 그 Delegate에 등록된 Callback이다.
```

라는 호출 관계를 이해해야 한다.

### 직접 호출되는 Custom Event

Blueprint Custom Event가 단순히 같은 객체 내부에서 한 번 호출되는 Entry Point라면 C++에서는 일반 함수가 더 자연스러울 수 있다.

```cpp
void AMyActor::ResetState()
{
    // ...
}
```

### Network Boundary를 넘는 Custom Event

Blueprint Custom Event가 `Run on Server`, `Run on Owning Client`, `Multicast` 등으로 설정되어 있었다면 일반 함수가 아니라 C++ RPC 의미를 보존해야 한다.

```cpp
UFUNCTION(Server, Reliable)
void ServerUseItem();
```

```cpp
void AMyActor::ServerUseItem_Implementation()
{
    // Server에서 실행할 로직
}
```

즉 **Custom Event라는 노드 종류만으로 C++ 형태를 결정할 수 없다.**

> 참고: Blueprint의 Replicated Custom Event와 C++ RPC는 동일한 Server/Client/NetMulticast 실행 규칙을 사용한다.  
> https://dev.epicgames.com/documentation/en-us/unreal-engine/remote-procedure-calls-in-unreal-engine

## 상태 소유자를 찾는다

Blueprint에서는 여러 객체의 변수를 Graph에서 바로 읽고 수정하기 쉬워서 상태의 소유권이 흐려질 수 있다.

예:

```text
Player Blueprint
→ GameMode 변수 변경
→ Widget Text 변경
→ Weapon 상태 변경
```

이 Graph를 C++로 그대로 옮기면 Player Class가 여러 시스템의 내부 상태를 직접 수정하는 구조가 그대로 남는다.

따라서 Variable을 옮길 때는 먼저 묻는다.

```text
이 값은 누가 소유해야 하는가?
```

예를 들어:

```text
CurrentHealth
→ HealthComponent

MatchPhase
→ GameState

CurrentWeapon
→ WeaponComponent 또는 Character

화면에 표시되는 Health Text
→ Widget이 표시하지만 원본 상태는 HealthComponent
```

이후에야 C++ Property를 결정한다.

```cpp
UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
float CurrentHealth;
```

핵심은 "`Blueprint Variable → C++ Member`"가 아니라:

```text
Blueprint에 있던 상태
        ↓
정확한 상태 소유자 결정
        ↓
필요한 Class/Component의 Member로 이동
```

이다.

## Object Reference와 Class Reference도 의도로 판단한다

Blueprint에서 선택 가능한 Object 변수가 보인다고 해서 무조건 `TObjectPtr`로 옮기는 것은 아니다.

### Class를 저장하는 경우

```text
어떤 Weapon 종류를 Spawn할 것인가?
```

```cpp
UPROPERTY(EditDefaultsOnly)
TSubclassOf<AWeapon> WeaponClass;
```

### 실제 Instance를 저장하는 경우

```text
현재 Spawn되어 장착된 Weapon은 무엇인가?
```

```cpp
UPROPERTY()
TObjectPtr<AWeapon> CurrentWeapon;
```

판단 질문:

```text
"설계도를 선택하는가?"
→ Class Reference

"현재 존재하는 객체를 가리키는가?"
→ Object Reference
```

변환 과정에서는 타입을 맞추는 것보다 **원래 변수의 의미를 복원하는 것**이 먼저다.

## Network Boundary를 확인한다

멀티플레이 Blueprint를 C++로 옮길 때 가장 먼저 추가해야 할 질문이다.

```text
이 로직은 어디에서 실행되어야 하는가?

Server?
Owning Client?
모든 Relevant Client?
Local Only?
```

예를 들어 Blueprint에서:

```text
Input
→ Custom Event: Run on Server
→ Damage 처리
```

였다면 C++에서:

```text
Input 함수
→ 일반 Local Function
→ Server RPC
→ Server Authority Gameplay 처리
```

처럼 경계를 유지해야 한다.

반대로 단순 Local UI 갱신까지 Server RPC로 옮기면 역할이 뒤섞인다.

따라서 Blueprint Graph를 읽을 때 실행 핀만 보는 것이 아니라:

```text
Actor의 Ownership
Replication 설정
Custom Event의 Replicates 옵션
State의 Authority
```

도 함께 확인해야 한다.

## Blueprint에 남겨야 할 것은 무엇인가

변환 목표를 "`Blueprint를 없애는 것`"으로 잡으면 오히려 구조가 나빠질 수 있다.

Epic의 가이드에서도 Blueprint와 C++를 함께 사용하는 방식을 전제로 하며, 복잡한 기반 로직을 C++로 옮기고 Blueprint에는 Content 제작과 조정에 적합한 API를 제공하는 방식을 설명한다.

### C++에 두기 좋은 것

```text
공통 Gameplay 규칙
재사용되는 기반 기능
Network Authority 처리
복잡한 상태 관리
Component 기본 구성
안정적인 API
```

### Blueprint에 남기기 좋은 것

```text
Mesh / Material / Sound 등 Asset 연결
Character별 수치 튜닝
연출
빠르게 반복 조정해야 하는 설정
C++ API 위에 얹는 프로젝트별 Variation
```

따라서:

```text
Blueprint → C++
```

가 아니라:

```text
Blueprint Prototype
        ↓
책임 분석
        ↓
안정적인 기반 로직 → C++
Content / Tuning / Variation → Blueprint Child
```

가 실제 목표에 가깝다.

## 변환 전 체크 순서

Blueprint Graph를 C++로 옮기기 전에 다음 순서로 분석한다.

```text
1. 이 Blueprint의 책임은 무엇인가?
        ↓
2. 로직의 호출 주체는 누구인가?
   - Engine Override
   - Delegate Callback
   - 직접 Function Call
   - RPC
        ↓
3. 상태는 누가 소유해야 하는가?
        ↓
4. 다른 객체와 어떤 방식으로 통신하는가?
   - Direct Reference
   - Interface
   - Delegate/Event Dispatcher
        ↓
5. Network Boundary가 존재하는가?
        ↓
6. C++로 옮길 부분과 BP에 남길 부분을 나눈다.
        ↓
7. 실행 결과가 기존 Blueprint와 동일한지 검증한다.
```

## 정리

- Blueprint → C++ 변환의 핵심은 Node를 C++ 문법으로 치환하는 것이 아니라 **책임과 호출 관계를 복원하는 것**이다.
- Custom Event는 일반 함수, RPC, Callback을 호출하는 함수 등 여러 의미를 가질 수 있으므로 Node 종류만 보고 변환 형태를 결정하지 않는다.
- Variable은 원래 Blueprint Class에 그대로 옮기기 전에 **실제 상태 소유자가 누구인지** 다시 판단한다.
- 멀티플레이에서는 Server/Client/Ownership/Replication 경계를 먼저 확인해야 원래 실행 의미를 보존할 수 있다.

## 관련 개념

- [Actor Lifecycle](../../../08/TIL/2026-08-24/Actor%20Lifecycle.md)
- [이벤트와 함수의 차이](../2026-07-31/이벤트와%20함수의%20차이.md)
- [Unreal Delegate](../2026-07-31/Unreal%20Delegate의%20기본%20구조.md)
- [UPROPERTY와 Property System](../2026-07-27/UPROPERTY와%20Property%20System.md)
- [Class Reference와 Object Reference](../2026-07-28/Class%20Reference와%20Object%20Reference.md)
- [C++와 Blueprint의 역할 분리](../2026-07-22/C++와%20Blueprint의%20역할%20분리.md)
- Replication / RPC
- Refactoring

## 추가로 확인할 내용

- 실제 프로젝트 Blueprint 하나를 선택해 호출 주체와 상태 소유자를 먼저 표시한 뒤 C++로 변환
- 변환 전/후 Server·Client 실행 위치 로그 비교
- C++로 옮기지 않고 Blueprint Child에 남긴 설정과 그 이유 기록
