# UDataTable과 FTableRowBase

## 개념과 원리

DataTable은 동일한 열 구조를 가진 여러 데이터 행을 관리하는 에셋이다. 보통 `FTableRowBase`를 상속한 `USTRUCT`를 행 타입으로 정의한다.
각 행은 Row Name으로 찾아볼 수 있으며 아이템 수치나 적 능력치처럼 항목이 많은 데이터에 사용할 수 있다.

## 행 구조와 데이터 읽기

DataTable은 `FTableRowBase`를 상속한 `USTRUCT`를 행의 형식으로 사용한다. 각 행은 Row Name으로 찾는다. 여러 개의 동일한 항목을 표 형태로 관리해야 할 때 편리하다.

테이블에서 행을 가져온 포인터를 무기한 안전하게 보관할 수 있다고 가정하지 않는 것이 좋다. 데이터가 필요할 때 조회하거나 별도 구조체에 복사하는 식으로 수명과 변경 가능성을 고려한다.

## 언제 사용하는가

- 같은 항목 구조의 데이터를 수십~수백 행으로 관리할 때.
- CSV 등의 표 형식 데이터를 게임 설정에 연결할 때.
- 특정 Row Name으로 데이터 값을 찾아야 할 때.

## 간단한 예시

```cpp
USTRUCT(BlueprintType)
struct FItemRow : public FTableRowBase
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    int32 Price = 0;
};
```

## 함께 보면 좋은 내용

[UDataAsset](UDataAsset.md)은 개별 에셋 단위의 구성이 편리하다. 두 방식 모두 게임 규칙 코드와 변경 가능한 데이터를 분리한다는 공통점이 있다.

## 정리하면서 확인할 점

첨부 텍스트에서 `DataTable` 마지막 항목은 비어 있다. 따라서 아래 코드는 실습 완료 기록이 아니라 API 형태를 이해하기 위한 예제다.
