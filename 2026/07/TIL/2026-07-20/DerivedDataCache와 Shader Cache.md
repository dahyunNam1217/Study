# DerivedDataCache와 Shader Cache

## 공부하게 된 이유

Material이 이상하게 보일 때 "DDC를 지우면 해결된다"는 말을 그대로 옮기려다가, 직접 경험하지 않은 사례를 경험처럼 쓰면 안 된다는 것을 깨닫고 DDC 자체의 개념부터 정리했다.

## 개념과 원리

- DDC는 원본 Asset을 보호하는 것이 아니라, 같은 입력에서 다시 만들 수 있는 비싼 계산 결과(Shader Compile, Texture Processing 등)를 캐싱하는 것이다.
- Cache Hit이면 결과를 재사용한다. 설정된 모든 계층에서 Miss가 났다면 필요한 데이터를 다시 생성하고 캐싱한다.
- Shader Compile 결과는 DDC가 다루는 대표적인 예시일 뿐, DDC 전체가 "Shader Cache 하나"인 것은 아니다.
- 한 캐시에서 Miss가 나면 설정된 다른 계층을 조회한다. 어느 계층에서든 Hit하면 파생 데이터를 재사용한다. 모두 Miss이면 필요할 때 다시 생성하므로 Editor 시작·Asset Load·Shader Compile 시간이 늘어날 수 있다. 원본 Material/Texture는 캐시와 별개다.
- UE 5.4 이후 기본 Local DDC는 Zen Store를 사용할 수 있어, Project 폴더의 `DerivedDataCache` 폴더만 지운다고 전체 Local DDC가 사라진다고 단정할 수 없다. 실제 상태는 `LogDerivedDataCache`로 확인한다.
- Local DDC는 개인 머신에, Shared DDC는 팀이 공유하는 캐시로, 팀 환경에서는 Shared DDC로 재계산 비용을 줄일 수 있다.

## 코드 예시

```text
Log 확인: LogDerivedDataCache
→ 어떤 Backend가 사용되는지
→ Cache가 발견됐는지
→ Local/Shared 상태는 어떤지
```

Cache 삭제가 실제로 무엇을 바꾸는지도 흐름으로 보면 더 명확하다.

```text
DDC 삭제
→ 원본 Material/Texture 삭제 아님
→ 다음 사용에서 다른 DDC 계층도 미스일 때 Derived Data 재생성
→ Editor 시작 / Asset Load / Shader Compile 시간 증가 가능
```

문제를 조사할 때는 곧바로 Cache를 지우지 않고 다음 순서를 우선한다.

```text
1. 실제 Error / Warning Log 확인
2. Asset Source / Setting 확인
3. DDC Backend Log(LogDerivedDataCache) 확인
4. Cache State 문제 가능성 확인
5. 필요한 범위의 Cache만 재생성
```

## 언제 사용하는가

- 언제 DDC를 의심? Material/Shader 이상 증상이 있을 때, 곧바로 Cache를 지우지 말고 먼저 실제 Error/Warning Log와 Asset Setting을 확인한 뒤 DDC 상태를 의심한다.
- 구분: "Cache 삭제"와 "원본 Asset 삭제"는 다르다. 다른 계층에서 적중하면 재생성하지 않는다. 공유 캐시 삭제는 팀의 적중률에도 영향을 줄 수 있다.
- 주의: DDC 삭제를 "정기 청소"처럼 습관적으로 하는 것, `Project/DerivedDataCache` 폴더 삭제로 전체 Local DDC가 초기화된다고 가정하는 것, 직접 측정하지 않은 "DDC 삭제로 해결됨" 사례를 경험처럼 기록하는 것.

## 정리

DDC는 원본을 대체하는 것이 아니라 재생성 가능한 고비용 계산 결과를 캐싱하는 것이며, 삭제는 진단 수단으로만 제한적으로 사용하고 실제 상태는 `LogDerivedDataCache`로 확인해야 한다.

## 참고 자료

- https://dev.epicgames.com/documentation/unreal-engine/using-derived-data-cache-in-unreal-engine
