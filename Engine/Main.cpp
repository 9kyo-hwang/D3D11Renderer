#include "Platform/WindowsApplication.h"
#include "Platform/WindowsWindow.h"

int LaunchWindowsStartup()
{
    WindowDefinition definition{1280, 720};

    WindowsApplication application;
    application.InitializeWindow(definition);
    application.MakeWindow().Show();
    
    // if(application->Isinitialized())
    while (true)
    {
        application.PumpMessages();
        // application->Tick()
    }    

    return 0;
}

void LaunchWindowsShutdown()
{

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
