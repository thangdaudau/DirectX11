#pragma once

#include "Direct3D.h"

namespace Core
{

template<typename T>
struct ShaderTraits;

template<>
struct ShaderTraits<ID3D11VertexShader>
{
    static constexpr const char* Entry   = "main";
    static constexpr const char* Profile = "vs_5_0";

    static HRESULT Create(
        ID3D11Device* device,
        ID3DBlob* blob,
        ID3D11VertexShader** out)
    {
        return device->CreateVertexShader(
            blob->GetBufferPointer(),
            blob->GetBufferSize(),
            nullptr,
            out
        );
    }
};

template<>
struct ShaderTraits<ID3D11PixelShader>
{
    static constexpr const char* Entry   = "main";
    static constexpr const char* Profile = "ps_5_0";

    static HRESULT Create(
        ID3D11Device* device,
        ID3DBlob* blob,
        ID3D11PixelShader** out)
    {
        return device->CreatePixelShader(
            blob->GetBufferPointer(),
            blob->GetBufferSize(),
            nullptr,
            out
        );
    }
};


template<typename T> 
class Shader
{
public:
    Shader(
        Direct3D* direct3D,
        const std::filesystem::path& path,
        const std::string& entryPoint = ShaderTraits<T>::Entry,
        const std::string& profile = ShaderTraits<T>::Profile)
    {
        CompileShader(path, entryPoint, profile);
        CreateShader(direct3D->GetDevice());
        if constexpr (std::is_same_v<T, ID3D11VertexShader>)
        {
            ReflectShader();
        } else {
            m_blob.Reset();
        }
    };

    ID3DBlob* GetBlob() const { return m_blob.Get(); };
    T* GetShader() const { return m_shader.Get(); };
    
    const std::vector<D3D11_INPUT_ELEMENT_DESC>& GetInputLayoutDesc() const { return m_inputLayoutDesc; }
    
private:
    bool CompileShader(const std::filesystem::path& path, const std::string& entryPoint, const std::string& profile)
    {
        UINT compileFlags = D3DCOMPILE_ENABLE_STRICTNESS;
    #ifdef CORE_DEBUG
        compileFlags |= D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION;
    #endif

        ComPtr<ID3DBlob> tempShaderBlob = nullptr;
        ComPtr<ID3DBlob> errorBlob = nullptr;

        if (FAILED(D3DCompileFromFile(
            path.wstring().c_str(),
            nullptr,
            D3D_COMPILE_STANDARD_FILE_INCLUDE,
            entryPoint.c_str(),
            profile.c_str(),
            compileFlags,
            0,
            &tempShaderBlob,
            &errorBlob
        ))) {
            CORE_ERROR("D3D11: Failed to read shader from file {}", std::filesystem::absolute(path).string());
            if (errorBlob != nullptr) {
                CORE_TRACE("D3D11: With message: {}", static_cast<const char*>(errorBlob->GetBufferPointer()));
            }
            return false;
        }

        m_blob = std::move(tempShaderBlob);
        return true;
    }

    void CreateShader(ID3D11Device* device)
    {
        if (FAILED(ShaderTraits<T>::Create(device, m_blob.Get(), &m_shader))) {
            CORE_ERROR("D3D11: Failed to create shader");
        }
    }

    void ReflectShader()
    {
        ComPtr<ID3D11ShaderReflection> reflector;
        D3DReflect(m_blob->GetBufferPointer(), m_blob->GetBufferSize(), IID_ID3D11ShaderReflection, (void**)&reflector);

        D3D11_SHADER_DESC shaderDesc;
        reflector->GetDesc(&shaderDesc);

        m_semanticNames.reserve(shaderDesc.InputParameters); // ĐCM "short string optimization"

        for (UINT i = 0; i < shaderDesc.InputParameters; i++)
        {
            D3D11_SIGNATURE_PARAMETER_DESC paramDesc;
            reflector->GetInputParameterDesc(i, &paramDesc);

            D3D11_INPUT_ELEMENT_DESC elementDesc;
            m_semanticNames.push_back(std::string(paramDesc.SemanticName));
            elementDesc.SemanticName = m_semanticNames.back().c_str();          // Chống dangling pointer
            elementDesc.SemanticIndex = paramDesc.SemanticIndex;
            elementDesc.InputSlot = 0;                                          // Mặc định slot 0 (sau này làm instancing thì sửa)
            elementDesc.AlignedByteOffset = D3D11_APPEND_ALIGNED_ELEMENT;       // Tự động tính offset
            elementDesc.InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
            elementDesc.InstanceDataStepRate = 0;

            // Xác định Format dựa trên Mask (Component count)
            if (paramDesc.Mask == 1) // 1 component (float)
            {
                if (paramDesc.ComponentType == D3D_REGISTER_COMPONENT_UINT32) elementDesc.Format = DXGI_FORMAT_R32_UINT;
                else if (paramDesc.ComponentType == D3D_REGISTER_COMPONENT_SINT32) elementDesc.Format = DXGI_FORMAT_R32_SINT;
                else if (paramDesc.ComponentType == D3D_REGISTER_COMPONENT_FLOAT32) elementDesc.Format = DXGI_FORMAT_R32_FLOAT;
            }
            else if (paramDesc.Mask <= 3) // 2 components (float2)
            {
                if (paramDesc.ComponentType == D3D_REGISTER_COMPONENT_FLOAT32) elementDesc.Format = DXGI_FORMAT_R32G32_FLOAT;
            }
            else if (paramDesc.Mask <= 7) // 3 components (float3)
            {
                if (paramDesc.ComponentType == D3D_REGISTER_COMPONENT_FLOAT32) elementDesc.Format = DXGI_FORMAT_R32G32B32_FLOAT;
            }
            else if (paramDesc.Mask <= 15) // 4 components (float4)
            {
                if (paramDesc.ComponentType == D3D_REGISTER_COMPONENT_FLOAT32) elementDesc.Format = DXGI_FORMAT_R32G32B32A32_FLOAT;
            }

            m_inputLayoutDesc.push_back(elementDesc);
        }
    }

    std::vector<D3D11_INPUT_ELEMENT_DESC> m_inputLayoutDesc;
    std::vector<std::string> m_semanticNames;
    
    ComPtr<ID3DBlob> m_blob = nullptr;
    ComPtr<T> m_shader = nullptr;
};


using VertexShader = Shader<ID3D11VertexShader>;
using PixelShader = Shader<ID3D11PixelShader>;

} // namespace Core