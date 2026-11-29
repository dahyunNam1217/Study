# ConstructorHelpers FObjectFinder

## 개념과 원리

`ConstructorHelpers::FObjectFinder`는 생성자에서 지정한 경로의 에셋을 찾아 C++ 객체 구성에 사용하는 헬퍼다. 에셋 경로를 소스에 직접 적는 방식이기 때문에 경로가 달라지면 수정이 필요할 수 있다.

## 참조를 코드에 고정한다는 의미

이 방식은 에셋 경로를 C++에 직접 적는다. 에셋 이름이나 위치를 바꾼 후 참조가 끊겼다면 경로와 리다이렉터를 확인해야 한다.

작업자가 에디터에서 에셋을 바꿔 끼워야 한다면 `UPROPERTY(EditDefaultsOnly)` 등의 참조를 노출하는 방식이 관리하기 쉬울 수 있다. 고정 경로가 필요할 때만 직접 찾아오는 편이 낫다.

## 언제 사용하는가

- 간단한 테스트 객체의 기본 메시를 C++ 생성자에서 지정할 때.
- Blueprint에서 참조를 넘기지 않고 고정된 기본 에셋이 필요한 경우.
- 에셋 경로와 C++ 클래스 사이의 연결 방식을 이해할 때.

## 코드 예시

```cpp
// UObject를 상속한 클래스의 생성자 안에서 사용하는 발췌. MeshComponent는 이미 생성되어 있어야 한다
static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshRef(
    TEXT("/Engine/BasicShapes/Cube.Cube"));
if (MeshRef.Succeeded())
{
    MeshComponent->SetStaticMesh(MeshRef.Object);
}
```

## 주의할 점

생성자 외부에서 `FObjectFinder`를 호출하는 패턴으로 사용하지 않는다. 경로 문자열을 직접 쓰는 만큼 에셋 이동·이름 변경에 취약해질 수 있다.

## 관련 문서

- [Hard Reference와 Soft Reference](Hard%20Reference와%20Soft%20Reference.md)
