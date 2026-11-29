# FText와 Localization

## 개념과 원리

`FText`는 사용자에게 보여줄 텍스트의 현지화를 염두에 둔 타입이다. `LOCTEXT`, `NSLOCTEXT` 같은 매크로를 통해 텍스트의 식별 정보와 원문을 정의하고 언리얼의 Localization 작업에서 활용할 수 있다.
화면에 출력되는 문자열이라고 해도 숫자·외부 사용자 이름처럼 번역 대상이 아닌 내용이 있기 때문에 구분이 필요하다.

## 번역 대상과 비번역 대상

버튼 이름·퀘스트 안내처럼 문구 자체를 번역해야 한다면 `LOCTEXT`/`NSLOCTEXT` 등을 통해 원문과 식별 정보를 갖는 것이 중요하다. 반면 계정 이름이나 입력한 서버 주소처럼 번역해서는 안 되는 값은 별도로 취급한다.

숫자는 `FText::AsNumber`, 날짜나 날짜와 시간은 `FText::AsDate` 또는 `FText::AsDateTime`으로 표시할 수 있다. 변환된 값을 문구에 넣을 때는 `FText::Format`을 사용한다.

## 언제 사용하는가

- 메뉴, 안내 문구, 퀘스트 설명처럼 언어별로 번역해야 하는 텍스트.
- 정해진 문구에 플레이어 이름·숫자 등을 삽입해야 하는 UI.
- 한글·영문 UI를 함께 만드는 프로젝트.

## 간단한 예시

```cpp
FText StartText = NSLOCTEXT("Menu", "StartButton", "시작");
FText CountText = FText::AsNumber(3);
```

## 다른 학습 내용과 연결

`FText::Format`은 텍스트의 형식과 변수 값을 결합하는 데 사용한다. [FString FName FText 비교](FString%20FName%20FText%20비교.md)와 함께 정리한다.

## 정리하면서 확인할 점

`FText::FromString`만 반복해서 사용하면 해당 문자열이 자동으로 번역 대상이 되는 것은 아니다. 로컬라이제이션용 문구는 원문과 키 관리가 필요하다.
