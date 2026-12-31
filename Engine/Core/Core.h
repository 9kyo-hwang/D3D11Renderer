#pragma once

// TODO: 설정이 늘어나면 PlatformCompilerSetup.h 파일 같은 걸로 분리하고 include
#ifdef _MSC_VER

// Engine과 Game은 동일한 MSVC 툴셋 및 런타임으로 함께 빌드

// DLLEXPORT 시 할 필요 없는 클래스나 STL 쪽도 싹 다 붙여야 하는데 현실적으로 불가능하니
// 경고 자체를 꺼버리기
#pragma warning(disable: 4251) // DLL 클래스의 비공개 DLL 인터페이스 멤버
#pragma warning(disable: 4275) // DLL 클래스의 비공개 DLL 인터페이스 기반 클래스

#endif

#ifdef BUILD_DLL
#define ENGINE_API __declspec(dllexport)
#else
#define ENGINE_API __declspec(dllimport)
#endif