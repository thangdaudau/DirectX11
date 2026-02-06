#include "FrameBuffer.h"

namespace Core
{
//

FrameBuffer::FrameBuffer(Direct3D* direct3D, const FrameBufferDesc &desc)
:   m_direct3D(direct3D), m_desc(desc)
{
    Invalidate();
}

void FrameBuffer::Resize(int width, int height)
{
    // Tránh resize về 0 gây crash
    if (width <= 0 || height <= 0 || (width == m_desc.Width && height == m_desc.Height))
        return;

    m_desc.Width = width;
    m_desc.Height = height;

    Invalidate();
}

void FrameBuffer::Bind()
{
    auto context = m_direct3D->GetContext();
    context->OMSetRenderTargets(1, m_renderTargetView.GetAddressOf(), m_depthStencilView.Get());

    CD3D11_VIEWPORT viewport(
        0.0f, 0.0f,
        (float)m_desc.Width,
        (float)m_desc.Height
    );
    context->RSSetViewports(1, &viewport);

    float color[] = { 0.2f, 0.2f, 0.2f, 1.0f };
    context->ClearRenderTargetView(m_renderTargetView.Get(), color);
    context->ClearDepthStencilView(m_depthStencilView.Get(), D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 1.0f, 0);
}

void FrameBuffer::Unbind()
{
    m_direct3D->BindBackBuffer();
}

void FrameBuffer::Invalidate()
{
    auto device = m_direct3D->GetDevice();

    D3D11_TEXTURE2D_DESC textureDesc = {};
    textureDesc.Width = m_desc.Width;
    textureDesc.Height = m_desc.Height;
    textureDesc.MipLevels = 1;
    textureDesc.ArraySize = 1;
    textureDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    textureDesc.SampleDesc.Count = 1;
    textureDesc.Usage = D3D11_USAGE_DEFAULT;
    textureDesc.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE; // Quan trọng: Vừa là đích vẽ, vừa là tài nguyên cho Shader (ImGui)
    textureDesc.CPUAccessFlags = 0;
    textureDesc.MiscFlags = 0;

    if (FAILED(device->CreateTexture2D(&textureDesc, nullptr, &m_colorTexture)))
    {
        CORE_ERROR("ImGui D3D11: Failed to create color buffer");
    }
    if (FAILED(device->CreateRenderTargetView(m_colorTexture.Get(), nullptr, &m_renderTargetView)))
    {
        CORE_ERROR("ImGui D3D11: Failed to create render target view");
    }
    if (FAILED(device->CreateShaderResourceView(m_colorTexture.Get(), nullptr, &m_shaderResourceView)))
    {
        CORE_ERROR("ImGui D3D11: Failed to create shader resource view");
    }

    D3D11_TEXTURE2D_DESC depthDesc = {};
    depthDesc.Width = m_desc.Width;
    depthDesc.Height = m_desc.Height;
    depthDesc.MipLevels = 1;
    depthDesc.ArraySize = 1;
    depthDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
    depthDesc.SampleDesc.Count = 1;
    depthDesc.Usage = D3D11_USAGE_DEFAULT;
    depthDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL;

    if (FAILED(device->CreateTexture2D(&depthDesc, nullptr, &m_depthTexture)))
    {
        CORE_ERROR("ImGui D3D11: Failed to create depth stencil buffer");
    }
    if (FAILED(device->CreateDepthStencilView(m_depthTexture.Get(), nullptr, &m_depthStencilView)))
    {
        CORE_ERROR("ImGui D3D11: Failed to create depth stencil view");
    }
}

} // namespace Core
