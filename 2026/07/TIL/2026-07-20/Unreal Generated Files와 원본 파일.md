# Unreal Generated Files와 원본 파일

## 궁금했던 점

"Intermediate/Binaries/Saved/DDC/.sln은 전부 파생 파일이라 지워도 안전하다"고 뭉뚱그렸다가, `Saved`에는 Autosave·Log·Local Config가 들어있어서 "재생성 가능"과 "삭제해도 아무것도 잃지 않음"이 다르다는 것을 확인하며 정리했다.

## 개념과 동작 방식

Unreal 프로젝트 파일은 세 범주로 나누는 것이 더 정확하다.

```text
1. Source / Authoring Data — 직접 보존해야 함
2. 재생성 가능한 Build/IDE Artifact
3. 재생성되지만 삭제 전 확인이 필요한 Local State/Cache
```

**Source/Authoring Data**: `Source/`, `Config/`, `Content/`, `*.uproject`, `*.Build.cs`. `Content/*.uasset`은 Binary지만 파생 Cache가 아니라 실제 Authoring 결과물이므로 "Binary File = Generated File"로 판단하면 안 된다. `Build/` 폴더도 이름만 보고 일괄 삭제 대상으로 보면 안 된다(Platform Build/Packaging Resource 포함 가능).

**재생성 가능한 Artifact**: `Intermediate`(Build 중간 산출물, UHT Generated Code 포함), `Binaries`(컴파일 결과), `.sln`/`.vcxproj`(IDE Metadata). 중요한 점은 **Unreal Build 자체는 `.sln/.vcxproj`를 기준으로 Source를 찾지 않는다**는 것이다. UBT는 Module/Target Build File을 기준으로 동작하므로, IDE에 파일이 안 보이는 것과 UBT가 그 Source를 못 찾는 것은 별개 문제다.

**삭제 전 확인이 필요한 Local State**: `Saved/`에는 Autosave, Log, Local Config가 포함된다. Engine이 다시 만들 수 있는 폴더이긴 하지만, 지금 필요한 Crash Log·Debugging Evidence·복구할 Autosave까지 함께 사라질 수 있다.

## 코드 예시

```text
적합한 Project File 재생성 상황
- Intermediate를 삭제함
- Module/Target 구조가 바뀜
- IDE에 새 Source가 표시되지 않음

부적합한 기대
- LNK2001 → Generate Project Files로 해결될 것이다
- UHT Macro 문법 오류 → Solution 재생성으로 해결
- Runtime Crash → .sln 재생성
```

## 언제 사용하는가

### 재생성·복구 가능성을 확인할 것
`Intermediate/`, `Binaries/` — 소스와 빌드 환경이 있으면 재생성할 수 있다. 소스가 없는 플러그인이나 배포 바이너리는 복구 경로를 먼저 확인한다.

### 삭제 전 반드시 확인할 것
`Saved/Logs`(기존 Debug Log 필요 여부), `Saved/Autosaves`(복구할 작업 존재 여부), `.sln/.vcxproj`(Project-specific IDE Preference 일부가 손실될 수 있음).

### 절대 삭제하면 안 되는 것
`Source/`, `Content/`, `Config/`, `*.uproject`, `*.uplugin` — 이들은 원본이며 재생성 대상이 아니다.

## 삭제/재생성 판단표

| 대상 | 다시 생성 가능 | 삭제 전 확인 |
|---|---:|---|
| `Intermediate/` | O | 현재 Build/IDE Process 종료 여부 |
| `Binaries/` | 조건부 | 필요한 로컬 실행 Binary가 있는지 |
| `.sln`/`.vcxproj` | O | IDE Local Setting 영향 가능 |
| `DerivedDataCache` | O | 재생성 시간/현재 Backend |
| `Saved/Logs` | 새 로그 생성 가능 | 기존 Debug Log 필요 여부 |
| `Saved/Autosaves` | 새 Autosave 생성 가능 | 복구할 작업 존재 여부 |
| `Source/`, `Content/`, `Config/` | X | 삭제 금지 |

## 헷갈리기 쉬운 부분

- `Saved` 폴더를 "완벽히 무손실"이라고 일반화하는 것 — Autosave/Log가 함께 사라질 수 있다.
- Build Error(Link Error, UHT 문법 오류, Runtime Crash)를 Generate Visual Studio Project Files로 해결하려는 것 — 이 기능은 IDE Metadata를 Source/Module 구조와 다시 맞추는 도구이지 Compile/Link/Runtime 문제를 직접 고치는 도구가 아니다.
- 수동 Folder 삭제와 IDE의 Clean/Rebuild Command를 완전히 같은 동작으로 취급하는 것 — 수동 삭제가 더 넓은 Local Artifact를 제거할 수 있다.
- DDC 삭제를 Binaries/Intermediate 삭제와 같은 선상에서 습관적으로 반복하는 것 — DDC는 재생성 비용이 상당히 클 수 있다.

## 정리

파일은 "원본/재생성 가능/재생성되지만 확인 필요"로 나눠서 보는 것이 안전하며, `Saved`처럼 재생성 가능해 보여도 Local State(Log, Autosave)가 함께 사라질 수 있는 폴더는 삭제 전 반드시 내용을 확인해야 한다.

## 관련 문서

- [DerivedDataCache와 Shader Cache](DerivedDataCache와%20Shader%20Cache.md)

## 참고 자료

- https://dev.epicgames.com/documentation/en-us/unreal-engine/unreal-engine-directory-structure
