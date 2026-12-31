#include <Core/EngineLoop.h>
#include <Core/EngineSettings.h>

// 전역으로 두고 싶다면, 초기화 시점 문제를 해결해야 함(Application을 값 타입으로 들고 있기 때문)
// UE에선 팩토리 패턴으로 컨트롤

int LaunchWindowsStartup()
{
    EngineSettings settings;

    EngineLoop engineLoop;

    engineLoop.Init(settings);

    while (!engineLoop.IsExitRequested())
    {
        engineLoop.Tick();
    }

    engineLoop.Exit();

    return 0;
}

void LaunchWindowsShutdown()
{
    
}

// TODO: Launch 함수에서 throw 던지는 걸 받아서 exception handling하는 코드 추가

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

