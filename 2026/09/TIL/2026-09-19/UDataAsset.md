# UDataAsset

## 개념과 원리

`UDataAsset`은 게임에서 사용하는 설정 데이터를 에셋으로 분리해 관리하기 위한 UObject 기반 타입이다. 데이터와 그 데이터를 처리하는 코드의 책임을 나누는 데 사용한다.
서로 다른 장비·스킬·적 설정이 같은 구조를 사용한다면 C++ 클래스에는 데이터 형식을 선언하고 개별 값은 에셋에서 관리하는 방식을 생각할 수 있다.

## DataAsset과 PrimaryDataAsset

`UDataAsset`은 에셋 단위로 설정 값을 저장하는 기본 형태다. `UPrimaryDataAsset`은 여기서 더 나아가 Asset Manager가 Primary Asset ID 및 Asset Bundle을 통해 관리할 수 있도록 하는 타입이다.

단순한 스킬 설정 몇 개를 보관한다면 기본 Data Asset으로도 충분할 수 있다. 여러 에셋을 식별하고 로딩·언로딩해야 하는 구조라면 Primary Data Asset을 추가로 공부할 만하다.

## 언제 사용하는가

- 여러 종류의 아이템이나 스킬 수치를 디자이너가 수정해야 할 때.
- 하드코딩한 데이터를 에셋으로 옮기고 싶을 때.
- 동일한 C++ 처리 로직에 다른 설정 값을 적용할 때.

## 코드 예시

```cpp
UCLASS(BlueprintType)
class UMyItemData : public UDataAsset
{
    GENERATED_BODY()
public:
    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    int32 Price = 0;
};
```

## 관련 문서

- [UDataTable과 FTableRowBase](UDataTable과%20FTableRowBase.md)
