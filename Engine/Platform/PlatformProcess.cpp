#include "PlatformProcess.h"

#include <Windows.h>

#include <string>
#include <system_error>

Path PlatformProcess::BaseDir()
{
    std::wstring buffer(MAX_PATH, L'\0');

    while (true)
    {
        const DWORD length = ::GetModuleFileNameW(
            nullptr,    // 현재 프로세스의 실행 파일 경로 획득. Engine.dll이라 Game.exe 위치 획득 가능
            buffer.data(),
            static_cast<DWORD>(buffer.size())
        );

        if (length == 0)
        {
            const DWORD error = ::GetLastError();
            throw std::system_error(static_cast<int>(error), std::system_category(), "GetModuleFileNameW");
        }

        if (length < buffer.size())
        {
            buffer.resize(length);
            return std::filesystem::path(buffer).parent_path();
        }

        buffer.resize(buffer.size() * 2);
    }
}