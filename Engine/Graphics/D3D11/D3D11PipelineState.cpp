#include "D3D11PipelineState.h"

#include "D3D11Device.h"

#include <Graphics/VertexDeclaration.h>
#include <Platform/PlatformProcess.h>

#include <d3dcompiler.h>

#include <cstddef>
#include <iterator>

namespace
{
    // 호출하는 쪽에서 (shaderDir / "DefaultVS", "MainVS", "vs_5_0") 이런 식으로 사용
    ComPtr<ID3DBlob> LoadShaderBytecode(const Path& shaderPath, const char* entryPoint, const char* target)
    {
        Path sourcePath = shaderPath;
        sourcePath.replace_extension(L".hlsl");

        // 엄격한 언어 규칙 적용
        UINT flags = D3DCOMPILE_ENABLE_STRICTNESS;

#if defined(_DEBUG)
        // 디버깅 정보 포함 + 최적화 생략
        flags |= D3DCOMPILE_DEBUG;
        flags |= D3DCOMPILE_SKIP_OPTIMIZATION;
#else
        // 높은 수준의 최적화 적용
        flags |= D3DCOMPILE_OPTIMIZATION_LEVEL3;
#endif

        ComPtr<ID3DBlob> bytecode;
        ComPtr<ID3DBlob> errorMsgs;

        // 지금은 D3DCompileFromFile()을 쓰지만 이후에 D3DReadFileToBlob()으로 cso 파일을 읽는 방식으로 변경될 예정
        const HRESULT result = ::D3DCompileFromFile(
            sourcePath.c_str(),
            nullptr,    // 한 HLSL 파일에서 여러 기능을 선택적으로 컴파일할 때, 기능 별로 전처리 매크로(USE_TEXTURE, ...)를 전달
            D3D_COMPILE_STANDARD_FILE_INCLUDE,
            entryPoint,
            target,
            flags,
            0,
            bytecode.GetAddressOf(),
            errorMsgs.GetAddressOf()
        );

        // _com_error 던지기 때문에 오류 메시지를 먼저 출력
        if (errorMsgs)
        {
            // 추후 로깅 시스템을 도입할 때 셰이더 경로, Entry Point, Target, 컴파일러 진단 메시지를 함께 기록
            ::OutputDebugStringA(static_cast<const char*>(errorMsgs->GetBufferPointer()));
        }

        ThrowIfFailed(result, sourcePath.c_str());
        return bytecode;
    }
}

D3D11PipelineState::D3D11PipelineState(D3D11Device& device)
{
    const Path shaderDir = PlatformProcess::BaseDir() / "Shaders";

    ComPtr<ID3DBlob> vsBytecode = LoadShaderBytecode(
        shaderDir / "DefaultVS",
        "MainVS",
        "vs_5_0"
    );

    ComPtr<ID3DBlob> psBytecode = LoadShaderBytecode(
        shaderDir / "DefaultPS",
        "MainPS",
        "ps_5_0"
    );

    ID3D11Device* nativeDevice = device.GetDevice();

    // Vertex Shader 생성
    ThrowIfFailed(nativeDevice->CreateVertexShader(
        vsBytecode->GetBufferPointer(),
        vsBytecode->GetBufferSize(),
        nullptr,
        _vertexShader.GetAddressOf()
    ), L"CreateVertexShader");

    // Pixel Shader 생성
    ThrowIfFailed(nativeDevice->CreatePixelShader(
        psBytecode->GetBufferPointer(),
        psBytecode->GetBufferSize(),
        nullptr,
        _pixelShader.GetAddressOf()
    ), L"CreatePixelShader");

    // InputLayout 정의: 바이트 배열이 "어떤 데이터"인지 해석할 수 있도록 하는 역할
    constexpr D3D11_INPUT_ELEMENT_DESC elements[] =
    {
        // 첫 번째 데이터: POSITION0, float3 
        {
            "POSITION",
            0,
            DXGI_FORMAT_R32G32B32_FLOAT,
            0,
            offsetof(Vertex, x),
            D3D11_INPUT_PER_VERTEX_DATA,
            0
        }
    };

    // Input Layout 생성
    ThrowIfFailed(nativeDevice->CreateInputLayout(
        elements,
        static_cast<UINT>(std::size(elements)),
        vsBytecode->GetBufferPointer(),
        vsBytecode->GetBufferSize(),
        _inputLayout.GetAddressOf()
    ), L"CreateInputLayout");
}

void D3D11PipelineState::Bind(ID3D11DeviceContext* context) const
{
    context->IASetInputLayout(_inputLayout.Get());
    context->IASetPrimitiveTopology(_primitiveTopology);

    context->VSSetShader(_vertexShader.Get(), nullptr, 0);
    context->PSSetShader(_pixelShader.Get(), nullptr, 0);
}
