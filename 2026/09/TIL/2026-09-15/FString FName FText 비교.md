# FString FName FText 비교

## 개념과 원리

세 타입 모두 문자열처럼 보이지만 보관하는 목적이 다르다.
- `FString`: 가공·검색·연결 등 문자열 내용을 다룰 때.
- `FName`: 자주 비교하는 이름, 식별자, 소켓·본·파라미터 이름 등.
- `FText`: 사용자에게 표시할 문장처럼 현지화가 필요한 텍스트.
단순히 화면에 표시한다는 이유로 모든 값을 `FString`으로 보관할 필요는 없다.

## 같은 문자열처럼 보여도 목적이 다름

`FName`은 이름 식별에, `FString`은 내용 조작에, `FText`는 사람이 읽는 문장에 초점을 둔다. 따라서 소켓 이름처럼 자주 비교하는 문자열과 UI에 표시할 문장을 똑같이 처리하지 않는 편이 좋다.

현지화된 `FText`를 `FString`으로 바꾸면 표시 문자열만 남고 텍스트 히스토리 정보는 유지되지 않는다. 번역할 문구를 가공해야 할 때는 `FText::Format` 같은 전용 API부터 검토한다.

## 언제 사용하는가

- 플레이어가 입력한 주소를 가공한다면 `FString`.
- 소켓 이름이나 데이터 키를 비교한다면 `FName`.
- HUD의 안내 문구와 메뉴 텍스트라면 `FText`.

## 간단한 예시

```cpp
FString Input = TEXT("127.0.0.1");
FName SocketName(TEXT("RightHandSocket"));
FText ButtonLabel = NSLOCTEXT("UI", "Start", "시작");
```

## 관련 개념

[TCHAR와 TEXT 매크로](TCHAR와%20TEXT%20매크로.md)와 연결된다. UI 문자열의 다국어 처리에는 [FText와 Localization](FText와%20Localization.md)을 참고한다.

## 구분할 부분

`FText::FromString(FString)`은 화면 표시용 `FText`를 만들 수 있지만, 현지화 가능한 원본 문구의 식별 정보까지 자동으로 제공하는 것은 아니다.
