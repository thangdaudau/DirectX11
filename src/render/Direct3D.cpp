#include "Direct3D.h"

namespace Core
{

bool Direct3D::Init(HWND windowHandler, int width, int height)
{
    m_swapChainWidth = width;
    m_swapChainHeight = height;
    D3D_FEATURE_LEVEL levels[] = {
        D3D_FEATURE_LEVEL_11_1,
        D3D_FEATURE_LEVEL_11_0,
        D3D_FEATURE_LEVEL_10_1,
        D3D_FEATURE_LEVEL_10_0,
        D3D_FEATURE_LEVEL_9_3,
        D3D_FEATURE_LEVEL_9_2,
        D3D_FEATURE_LEVEL_9_1,
    };
    
    UINT deviceFlags = D3D11_CREATE_DEVICE_BGRA_SUPPORT;
#ifdef CORE_DEBUG
    deviceFlags |= D3D11_CREATE_DEVICE_DEBUG;
#endif

    DXGI_SWAP_CHAIN_DESC desc{};
    
    desc.BufferDesc.Width = m_swapChainWidth;
    desc.BufferDesc.Height = m_swapChainHeight;
    desc.BufferDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    
    desc.SampleDesc.Count = 1;
    desc.SampleDesc.Quality = 0;
    
    desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    desc.BufferCount = 2;
    desc.OutputWindow = windowHandler;
    desc.Windowed = TRUE;
    desc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
    desc.Flags = {};

    HRESULT hr = D3D11CreateDeviceAndSwapChain(
        nullptr,
        D3D_DRIVER_TYPE_HARDWARE,
        0,
        deviceFlags,
        levels,
        ARRAYSIZE(levels),
        D3D11_SDK_VERSION,
        &desc,
        &m_swapchain,
        &m_device,
        nullptr,
        &m_context
    );

    if (FAILED(hr)) {
        CORE_FATAL("D3D11: Failed to create device and device Context");
        return false;
    }

    if (!CreateSwapChainResources()) {
        return false;
    }
#ifdef CORE_DEBUG
    if (FAILED(m_device.As(&m_debugger))) {
        CORE_ERROR("D3D11: Failed to get the debug layer from the device");
    }
#endif

    return CreateDepthStencil();
}

bool Direct3D::CreateSwapChainResources()
{
    ComPtr<ID3D11Texture2D> swapchainBuffer = nullptr;
    if (FAILED(m_swapchain->GetBuffer(
        0, 
        IID_PPV_ARGS(&swapchainBuffer)
    ))) {
        CORE_FATAL("D3D11: Failed to get Back Buffer from the SwapChain");
        return false;
    }
    
    if (FAILED(m_device->CreateRenderTargetView(
        swapchainBuffer.Get(),
        nullptr,
        &m_rtView
    ))) {
        CORE_FATAL("D3D11: Failed to create RTV from Back Buffer");
        return false;
    }
    return true;
}

bool Direct3D::CreateDepthStencil()
{
    CD3D11_TEXTURE2D_DESC depthStencilDesc(
        DXGI_FORMAT_D24_UNORM_S8_UINT,
        m_swapChainWidth,
        m_swapChainHeight,
        1,
        1,
        D3D11_BIND_DEPTH_STENCIL
    );
    ComPtr<ID3D11Texture2D> depthStencilBuffer = nullptr;
    if (FAILED(m_device->CreateTexture2D(
        &depthStencilDesc,
        nullptr,
        &depthStencilBuffer
    ))) {
        CORE_FATAL("D3D11: failed to create depth stencil buffer");
        return false;
    }


    CD3D11_DEPTH_STENCIL_VIEW_DESC depthStencilViewDesc(D3D11_DSV_DIMENSION_TEXTURE2D);

    if (FAILED(m_device->CreateDepthStencilView(
        depthStencilBuffer.Get(),
        &depthStencilViewDesc,
        &m_dsView
    ))) {
        CORE_FATAL("D3D11: failed to create depth stencil view");
        return false;
    }
    return true;
}

void Direct3D::DestroySwapChainResources()
{
    m_rtView.Reset();
    m_dsView.Reset();
}

void Direct3D::ResizeBackBuffer(int width, int height)
{
    m_swapChainWidth = width;
    m_swapChainHeight = height;
    m_context->ClearState();
    m_context->Flush();
    DestroySwapChainResources();
    if (FAILED(m_swapchain->ResizeBuffers(
        0,
        width,
        height,
        DXGI_FORMAT_B8G8R8A8_UNORM,
        0
    ))) {
        CORE_FATAL("D3D11: Failed to recreate SwapChain buffers");
    }
    CreateSwapChainResources();
    CreateDepthStencil();
}

void Direct3D::BindBackBuffer()
{
    CD3D11_VIEWPORT viewport(
        0.0f, 0.0f,
        (float) m_swapChainWidth,
        (float) m_swapChainHeight
    );
    m_context->RSSetViewports(1, &viewport);
    m_context->OMSetRenderTargets(1, m_rtView.GetAddressOf(), m_dsView.Get());
}

void Direct3D::Present(bool vsync)
{
    CORE_ASSERT(SUCCEEDED(m_swapchain->Present(vsync ? 1: 0, 0)));
}

void Direct3D::Terminate()
{
    if (m_context != nullptr) {
        m_context->ClearState();
        m_context->Flush();
    }
#ifdef CORE_DEBUG
    // m_rtView.Reset();
    // m_dsView.Reset();
    // m_swapchain.Reset();
    // m_context.Reset();
    m_debugger->ReportLiveDeviceObjects(D3D11_RLDO_DETAIL);
    // m_debugger.Reset();
#endif
}

} // namespace Core
