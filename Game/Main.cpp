#include <Core/EngineLoop.h>
#include <Core/EngineSettings.h>

#include <comdef.h>
#include <format>

#include "TestLevel.h"

// 전역으로 두고 싶다면, 초기화 시점 문제를 해결해야 함(Application을 값 타입으로 들고 있기 때문)
// UE에선 팩토리 패턴으로 컨트롤
int GuardedMain()
{
    EngineSettings settings;
    EngineLoop engineLoop;

    struct EngineLoopCleanupGuard
    {
        EngineLoop& loop;
        ~EngineLoopCleanupGuard() noexcept
        {
            loop.Exit();
        }
    } cleanupGuard{ engineLoop };

    engineLoop.Init(settings);

    Engine::Get().OpenLevel(std::make_shared<TestLevel>());

    while (!engineLoop.IsExitRequested())
    {
        engineLoop.Tick();
    }

    return 0;
}

int LaunchWindowsStartup()
{
    try
    {
        return GuardedMain();
    }
    catch (const _com_error& e)
    {
        const std::wstring message = std::format(
            L"HRESULT: 0x{:08X}\n{}",
            static_cast<unsigned long>(e.Error()),
            e.ErrorMessage()
        );

        ::MessageBox(
            nullptr,
            message.c_str(),
            L"COM Error",
            MB_OK | MB_ICONERROR
        );

        return 1;
    }
    catch (const std::exception& e)
    {
        ::MessageBoxA(
            nullptr,
            e.what(),
            "Engine Error",
            MB_OK | MB_ICONERROR
        );

        return 1;;
    }

    return 0;
}

void LaunchWindowsShutdown()
{
    // TODO: 로그, 설정, 플랫폼 환경 등 최종 정리
}

#if _DEBUG
int main(int argc, char* argv[])
{
    int Result = LaunchWindowsStartup();
    LaunchWindowsShutdown();
    return Result;
}
#else
#include <Windows.h>
int CALLBACK WinMain(
    _In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPSTR lpCmdLine,
    _In_ int nShowCmd)
{
    int Result = LaunchWindowsStartup();
    LaunchWindowsShutdown();
    return Result;
}
#endif