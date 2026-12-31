#pragma once

#define NONCOPYABLE(TypeName) \
    TypeName(TypeName&&) = delete; \
    TypeName(const TypeName&) = delete; \
    TypeName& operator=(const TypeName&) = delete; \
    TypeName& operator=(TypeName&&) = delete;

// TODO: D3D Renderer가 도입될 때 복사만 막고 이동은 허용해야 할 경우 아래를 수정하고 기존은 매크로로 대체
// 멤버 변수가 없는 빈 클래스라 컴파일러가 EBO(Empty Base Optimization)를 통해 추가 메모리 비용 삭제
class Noncopyable
{
protected:
    // 직접 생성 차단, 파생 클래스 생성/소멸 가능
    Noncopyable() = default;
    ~Noncopyable() = default;

public:
    // 명시적인 복사/이동 삭제
    Noncopyable(const Noncopyable&) = delete;
    Noncopyable& operator=(const Noncopyable&) = delete;
    Noncopyable(Noncopyable&&) = delete;
    Noncopyable& operator=(Noncopyable&&) = delete;
};