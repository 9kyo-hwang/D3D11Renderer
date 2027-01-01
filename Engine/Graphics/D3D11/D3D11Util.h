#pragma once

#include <Windows.h>
#include <comdef.h>
#include <wrl/client.h>

using Microsoft::WRL::ComPtr;

inline void ThrowIfFailed(HRESULT result, const wchar_t* message = nullptr)
{
    if (FAILED(result))
    {
        if (message)
        {
            ::OutputDebugStringW(message);
            ::OutputDebugStringW(L"\n");
        }

        throw _com_error(result);
    }
}