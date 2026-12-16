#pragma once

#include "Direct3D.h"

namespace Core
{
//

struct FrameBufferDesc
{
    int Width = 1200;
    int Height = 900;
};

class FrameBuffer
{
public:
    FrameBuffer(Direct3D* direct3D, const FrameBufferDesc& desc);
    ~FrameBuffer() = default;

    void Resize(int width, int height);

    // Gọi trước khi render Game
    void Bind();
    // Gọi sau khi render Game xong (để trả lại quyền cho ImGui vẽ lên màn hình chính)
    void Unbind();

    int ReadPixel(int x, int y);

    // Lấy cái Texture ID để ném cho ImGui hiển thị
    ID3D11ShaderResourceView* GetShaderResourceView() const { return m_shaderResourceView.Get(); }

    const FrameBufferDesc& GetSpecification() const { return m_desc; }

private:
    void Invalidate();

private:
    Direct3D* m_direct3D;
    FrameBufferDesc m_desc;

    // Render target chính, depth stencil chính, và shader resource để lấy tài nguyên đã vẽ ở render target để đưa cho Dear ImGUI
    ComPtr<ID3D11Texture2D> m_colorTexture;
    ComPtr<ID3D11RenderTargetView> m_renderTargetView;
    ComPtr<ID3D11ShaderResourceView> m_shaderResourceView;
    ComPtr<ID3D11Texture2D> m_depthTexture;
    ComPtr<ID3D11DepthStencilView> m_depthStencilView;

    // Render target để đặt entityId vào đó, tài nguyên để truy ngược entityId
    ComPtr<ID3D11Texture2D> m_stagingTexture;
    ComPtr<ID3D11Texture2D> m_entityIdTexture;
    ComPtr<ID3D11RenderTargetView> m_entityIdRTV;
};
} // namespace Core
