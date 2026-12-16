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
    ID3D11RenderTargetView* rtvs[] = {
        m_renderTargetView.Get(),
        m_entityIdRTV.Get()
    };
    auto context = m_direct3D->GetContext();
    context->OMSetRenderTargets(sizeof(rtvs) / sizeof(ID3D11RenderTargetView*), rtvs, m_depthStencilView.Get());

    CD3D11_VIEWPORT viewport(
        0.0f, 0.0f,
        (float)m_desc.Width,
        (float)m_desc.Height
    );
    context->RSSetViewports(1, &viewport);

    float color[] = { 0.2f, 0.2f, 0.2f, 1.0f };
    context->ClearRenderTargetView(m_renderTargetView.Get(), color);
    float clear_value[4] = { -1, 0, 0, 0 };
    context->ClearRenderTargetView(m_entityIdRTV.Get(), clear_value);
    context->ClearDepthStencilView(m_depthStencilView.Get(), D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 1.0f, 0);
}

void FrameBuffer::Unbind()
{
    m_direct3D->BindBackBuffer();
}

int FrameBuffer::ReadPixel(int x, int y)
{
    if (x >= m_desc.Width || y >= m_desc.Height || x < 0 || y < 0)
    {
        return -1;
    }
    D3D11_BOX box;
    box.left = x;
    box.right = x + 1;
    box.top = y;
    box.bottom = y + 1;
    box.front = 0;
    box.back = 1;
    m_direct3D->GetContext()->CopySubresourceRegion(
        m_stagingTexture.Get(),
        0,
        0, 0, 0,
        m_entityIdTexture.Get(),
        0,
        &box
    );

    D3D11_MAPPED_SUBRESOURCE mappedResource;
    m_direct3D->GetContext()->Map(
        m_stagingTexture.Get(),
        0,
        D3D11_MAP_READ,
        0,
        &mappedResource
    );
    int* data = (int*)mappedResource.pData;
    int readedValue = *data;
    m_direct3D->GetContext()->Unmap(
        m_stagingTexture.Get(),
        0
    );
    return readedValue;
}

void FrameBuffer::Invalidate()
{
    auto device = m_direct3D->GetDevice();

    D3D11_TEXTURE2D_DESC textureDesc = {};
    textureDesc.Width = m_desc.Width;
    textureDesc.Height = m_desc.Height;
    textureDesc.MipLevels = 1;
    textureDesc.ArraySize = 1;
    textureDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM_SRGB;
    textureDesc.SampleDesc.Count = 1;
    textureDesc.Usage = D3D11_USAGE_DEFAULT;
    textureDesc.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE; // Quan trọng: Vừa là đích vẽ, vừa là tài nguyên cho Shader (ImGui)
    textureDesc.CPUAccessFlags = 0;
    textureDesc.MiscFlags = 0;

    if (FAILED(device->CreateTexture2D(&textureDesc, nullptr, &m_colorTexture)))
    {
        CORE_ERROR("Failed to create color buffer");
    }
    if (FAILED(device->CreateRenderTargetView(m_colorTexture.Get(), nullptr, &m_renderTargetView)))
    {
        CORE_ERROR("Failed to create render target view");
    }
    if (FAILED(device->CreateShaderResourceView(m_colorTexture.Get(), nullptr, &m_shaderResourceView)))
    {
        CORE_ERROR("Failed to create shader resource view");
    }

    D3D11_TEXTURE2D_DESC entityIdTextureDesc;
    entityIdTextureDesc.Format = DXGI_FORMAT_R32_SINT;
    entityIdTextureDesc.Width = m_desc.Width;
    entityIdTextureDesc.Height = m_desc.Height;
    entityIdTextureDesc.ArraySize = 1;
    entityIdTextureDesc.MipLevels = 1;
    entityIdTextureDesc.BindFlags = D3D11_BIND_RENDER_TARGET;
    entityIdTextureDesc.Usage = D3D11_USAGE_DEFAULT;
    entityIdTextureDesc.CPUAccessFlags = 0;
    entityIdTextureDesc.SampleDesc.Count = 1;
    entityIdTextureDesc.SampleDesc.Quality = 0;
    entityIdTextureDesc.MiscFlags = 0;
    if (FAILED(device->CreateTexture2D(&entityIdTextureDesc, nullptr, &m_entityIdTexture)))
    {
        CORE_ERROR("Failed to create entityId buffer");
    }
    if (FAILED(device->CreateRenderTargetView(m_entityIdTexture.Get(), nullptr, &m_entityIdRTV)))
    {
        CORE_ERROR("Failed to create entityId render target view");
    }

    D3D11_TEXTURE2D_DESC stagingTextureDesc = entityIdTextureDesc;
    stagingTextureDesc.Width = 1;
    stagingTextureDesc.Height = 1;
    stagingTextureDesc.Usage = D3D11_USAGE_STAGING;
    stagingTextureDesc.BindFlags = 0;
    stagingTextureDesc.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
    if (FAILED(device->CreateTexture2D(&stagingTextureDesc, nullptr, &m_stagingTexture)))
    {
        CORE_ERROR("Failed to create staging buffer");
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
        CORE_ERROR("Failed to create depth stencil buffer");
    }
    if (FAILED(device->CreateDepthStencilView(m_depthTexture.Get(), nullptr, &m_depthStencilView)))
    {
        CORE_ERROR("Failed to create depth stencil view");
    }
}

} // namespace Core
