# Hard Reference와 Soft Reference

## 개념과 원리

Hard Reference는 다른 객체·에셋을 직접 참조하여 로딩 의존성을 만들 수 있다. Soft Reference는 대상 에셋의 경로 기반 참조를 보관하고 로딩을 별도로 제어하는 데 사용할 수 있다.
큰 에셋이 많을 때 모든 것을 곧바로 로드하지 않기 위한 개념으로 중요하다.

## 참조와 로딩 시점

Hard Reference는 참조 대상 에셋에 강한 로딩 의존성을 형성할 수 있다. Soft Reference는 에셋 경로 기반 참조를 보관하고 필요할 때 로딩할 수 있게 해 준다.

Soft Reference는 **참조 방식**이지 자동 비동기 로더는 아니다. 실제로 언제 동기·비동기 로딩할지는 별도로 결정해야 한다. UObject의 수명이 끝나는 상황을 관찰할 때 사용하는 `TWeakObjectPtr`와는 목적이 다르다.

## 언제 사용하는가

- 레벨 진입 시 불필요한 리소스 로딩을 줄이고 싶을 때.
- 특정 상황에만 등장하는 캐릭터·UI·무기 에셋을 참조할 때.
- Blueprint 자산 간 직접 참조가 복잡해질 때.

## 관련 개념

`TSoftObjectPtr`, `TSoftClassPtr`, `FSoftObjectPath`가 관련 타입이다. 클래스 참조와 일반 객체 참조의 차이는 [TSubclassOf와 TSoftClassPtr](../2026-09-18/TSubclassOf%EC%99%80%20TSoftClassPtr.md)에 정리했다.

## 구분할 부분

Soft Reference를 선언했다고 비동기 로딩이 저절로 일어나는 것은 아니다. 실제 로딩 함수와 호출 시점을 따로 설계해야 한다.
