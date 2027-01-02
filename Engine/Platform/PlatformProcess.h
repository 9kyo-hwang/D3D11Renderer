#pragma once

#include <filesystem>

using Path = std::filesystem::path;

// 실행 중인 프로세스의 위치를 얻는 역할
// 현재 프로젝트가 빌드 시 $(OutDir)Shaders 에 셰이더 파일 복사
// 실행 시점에 $(OutDir)라는 VS 매크로를 C++ 코드로 사용할 수 없음 -> 위치 획득 필요
class PlatformProcess
{
public:
    static Path BaseDir();
};

