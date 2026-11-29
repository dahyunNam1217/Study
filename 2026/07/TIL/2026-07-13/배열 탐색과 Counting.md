# 배열 탐색과 Counting

## 공부하게 된 이유

게임 코드에서 배열을 순회할 때, 알고리즘 자체보다 "무엇을 찾는가"와 "이 데이터에 배열이 맞는 구조인가"를 먼저 판단해야 한다는 것을 정리했다.

## 개념과 원리

- Linear Search는 `O(N)`이며, 핵심은 문법이 아니라 목적(첫 번째 하나만 필요한가, 전부 필요한가, 개수만 필요한가)을 먼저 정하는 것이다.
- 첫 번째 하나만 필요하면 찾는 즉시 `break`/`return`으로 종료한다. Unreal은 "못 찾음"을 `INDEX_NONE`으로 표현하는 경우가 많다.
- Counting은 `++` 자체보다, "무엇을 하나의 유효한 데이터로 볼 것인가"라는 조건 정의가 더 중요하다.
- 값 범위가 작은 정수라면 Frequency Array로 중복/개수를 셀 수 있지만, `FName`/`FString`/GUID처럼 범위가 넓다면 `TSet`/`TMap`이 더 적합할 수 있다.
- 단순 존재 확인이라면 직접 Loop 대신 `TArray::Contains()`, `Find()`가 의도를 더 명확히 드러낸다.

## 코드 예시

```cpp
int32 FindItemIndex(const TArray<FName>& Items, const FName Target)
{
    for (int32 Index = 0; Index < Items.Num(); ++Index)
    {
        if (Items[Index] == Target)
        {
            return Index;
        }
    }
    return INDEX_NONE;
}
```

## 언제 사용하는가

- 검색과 동시에 복합 조건 처리가 필요할 때.
- 중복 여부만 중요하고 동일 Key를 한 번만 보관하면 될 때.
- 구분: "배열을 잘 순회하는 법"과 "이 데이터에 배열이 정말 맞는가"는 다른 질문이다.
- 주의: `Find()`의 인덱스는 `INDEX_NONE`인지 확인하고, `Contains()`의 결과는 bool로 판단한다. 한 Loop에 검색·상태 변경·삭제·UI 갱신을 섞거나 순회 중 Container를 바꾸는 것도 주의한다.

## 정리

탐색 최적화는 "Loop가 있다"가 아니라 데이터 크기, 호출 빈도, 중복 가능성, Key 조회 필요성을 함께 보고 판단해야 하며, 자료구조 선택이 Loop 최적화보다 먼저다.

## 참고 자료

- https://dev.epicgames.com/documentation/en-us/unreal-engine/array-containers-in-unreal-engine
