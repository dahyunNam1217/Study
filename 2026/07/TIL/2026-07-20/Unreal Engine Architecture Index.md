# Unreal Engine Architecture Index

기능을 구현하다 막혔을 때 "이건 어느 구조의 문제인가"를 먼저 분류하려고 만든 목차다. 개별 API 사용법은 각 문서에서 다룬다.

## 두 축

```text
Engine / Build   Module, Build.cs, Public/Private, API Export, UBT·UHT, Reflection·UObject
Gameplay         World, GameInstance, GameMode·GameState, Controller, PlayerState, Pawn, Actor·Component
```

## 질문별 시작 문서

| 막힌 질문 | 문서 |
|---|---|
| 이 코드는 어느 Module에 속하고, Runtime인가 Editor인가 | [Unreal Module System](Unreal%20Module%20System.md) |
| 이 의존성이 내 Public Header에 노출되는가 | [Public/Private Source와 Build.cs Dependency](Unreal%20Module의%20Public%20Private%20Source%20구조와%20Build.cs%20Dependency.md) |
| 다른 Module이 이 Symbol을 직접 써야 하는가 | [API 매크로와 Export/Import](Unreal%20API%20매크로%20모듈%20간%20Export%20Import.md) |
| 이 오류는 UHT·Compiler·Linker 중 어디인가 | [빌드 파이프라인 로그로 실패 단계 판별하기](Unreal%20빌드%20파이프라인%20로그로%20실패%20단계%20판별하기.md) |
| UObject인가, Actor인가, Component인가 | [Unreal 객체 계층과 UObject](../2026-07-24/Unreal%20객체%20계층과%20UObject.md) |
| UPROPERTY·UFUNCTION은 왜 필요한가 | [Unreal Reflection System](../2026-07-27/Unreal%20Reflection%20System.md) |
| CDO인가 런타임 인스턴스인가, GC가 이 참조를 추적하는가 | [CDO와 Class Defaults](../2026-07-28/CDO와%20Class%20Defaults.md), [UObject Reference와 TObjectPtr](../2026-07-28/UObject%20Reference와%20TObjectPtr.md) |
| 이 상태와 규칙은 어느 Framework 클래스에 있어야 하는가 | [Unreal Gameplay Framework](../2026-07-24/Unreal%20Gameplay%20Framework.md) |
| 서버만, 모든 클라이언트, 소유 클라이언트 중 누가 알아야 하는가 | [Client-Server Architecture와 서버 권한](../2026-07-14/Client-Server%20Architecture와%20서버%20권한.md) |
| Actor의 정체성인가, 재사용할 Component 기능인가 | [Component 기반 책임 분리](../../../08/TIL/2026-08-31/Component%20기반%20책임%20분리%20Composition%20over%20Inheritance.md) |
| C++와 Blueprint 중 누가 무엇을 소유하는가 | [C++와 Blueprint의 역할 분리](../2026-07-22/C++와%20Blueprint의%20역할%20분리.md) |

## 기능을 어디에 둘지 정하는 순서

1. 이 기능의 상태는 누가 소유하는가
2. World·프로세스·경기·플레이어 중 어느 수명인가
3. 서버, 모든 클라이언트, 소유 클라이언트 중 누가 알아야 하는가
4. Actor 자체의 책임인가, 재사용 가능한 Component 기능인가
5. 다른 Module과 API 경계를 넘는가
6. C++가 핵심 API를 갖고 Blueprint가 콘텐츠를 설정하는 구조가 맞는가

## 정리

구조를 안다는 것은 클래스 이름을 외우는 것이 아니라, 책임·수명·가시성·권한·의존성을 기준으로 기능의 위치를 정할 수 있다는 것이다.
