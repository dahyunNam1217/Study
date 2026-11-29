# Possess UnPossess OnPossess

## 개념과 원리

`Possess`는 Controller가 Pawn을 제어 대상으로 연결하는 함수이고 `UnPossess`는 그 관계를 해제한다. `OnPossess`는 제어 대상이 바뀔 때의 처리 지점으로 활용할 수 있다.
Controller는 명령을 내리는 역할, Pawn은 월드에서 움직이거나 상호작용하는 역할이라는 차이를 유지하면 이해하기 쉽다.

## Possession과 Ownership

Possess는 Controller가 특정 Pawn을 제어하도록 연결하는 과정이다. 네트워크에서 RPC의 Owning Connection을 판정하는 Ownership과 밀접하지만, 두 용어가 완전히 같은 뜻은 아니다.

UnPossess 이후 기존 Pawn을 더 이상 현재 조작 대상으로 가정하지 않아야 한다. 관전 모드 전환이나 리스폰처럼 조작 대상이 바뀌는 흐름에서 특히 중요하다.

## 언제 사용하는가

- 사망 후 관전 Pawn으로 전환할 때.
- 플레이어가 다른 캐릭터를 조종하게 할 때.
- AIController가 NPC를 제어하도록 연결할 때.

## 코드 예시

```cpp
// 서버 권한이 있는 코드에서 제어 대상 변경
Controller->Possess(NewPawn);
```

제어를 해제해야 하는 별도 상황에서는 다음 호출을 사용한다.

```cpp
Controller->UnPossess();
```

## 주의할 점

Pawn을 Possess했다고 해서 입력 바인딩이나 UI 상태가 모두 자동으로 올바르게 전환되는 것은 아니다. Local Controller의 입력 설정까지 확인해야 한다.

## 관련 문서

- [PlayerController와 Pawn 초기화 순서](../2026-09-22/PlayerController와%20Pawn%20초기화%20순서.md)
