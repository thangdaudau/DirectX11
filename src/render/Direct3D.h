#pragma once

namespace Core
{

template<typename T>
using ComPtr = Microsoft::WRL::ComPtr<T>;

class Direct3D
{
public:
    bool Init(HWND windowHandler, int width, int height);
    bool CreateSwapChainResources();
    bool CreateDepthStencil();
    void DestroySwapChainResources();
    void ResizeBackBuffer(int width, int height);
    void BindBackBuffer();
    void Present(bool vsync);
    void Terminate();

    ID3D11Device*           GetDevice() const { return m_device.Get(); }
    ID3D11DeviceContext*    GetContext() const { return m_context.Get(); }
    IDXGISwapChain*         GetSwapChain() const { return m_swapchain.Get(); }
    ID3D11RenderTargetView* GetRTV() const { return m_rtView.Get(); }
    ID3D11DepthStencilView* GetDSV() const { return m_dsView.Get(); }
    
private:
    int m_swapChainWidth;
    int m_swapChainHeight;
    ComPtr<ID3D11Device> m_device = nullptr;
    ComPtr<ID3D11DeviceContext> m_context = nullptr;
    ComPtr<IDXGISwapChain> m_swapchain = nullptr;
    ComPtr<ID3D11RenderTargetView> m_rtView = nullptr;
    ComPtr<ID3D11DepthStencilView> m_dsView = nullptr;
#ifdef CORE_DEBUG
    ComPtr<ID3D11Debug> m_debugger = nullptr;
#endif
};

} // namespace Core
