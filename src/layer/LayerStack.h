#pragma once

#include "Layer.h"

namespace Core
{


class LayerStack
{
public:
    LayerStack() = default;
    ~LayerStack();

    void PushLayer(Scope<Layer> layer);
    void PushOverlay(Scope<Layer> overlay);
    
    // Pop sẽ tìm và... HỦY DIỆT luôn Layer đó (vì Scope sở hữu nó mà)
    void PopLayer(Layer* layer);
    void PopOverlay(Layer* overlay);

    // Iterator giờ sẽ trả về Scope<Layer>
    std::vector<Scope<Layer>>::iterator begin() { return m_Layers.begin(); }
    std::vector<Scope<Layer>>::iterator end() { return m_Layers.end(); }
    std::vector<Scope<Layer>>::reverse_iterator rbegin() { return m_Layers.rbegin(); }
    std::vector<Scope<Layer>>::reverse_iterator rend() { return m_Layers.rend(); }

    std::vector<Scope<Layer>>::const_iterator begin() const { return m_Layers.begin(); }
    std::vector<Scope<Layer>>::const_iterator end() const { return m_Layers.end(); }

private:
    std::vector<Scope<Layer>> m_Layers; // <-- Thay đổi ở đây
    unsigned int m_LayerInsertIndex = 0;
};

} // namespace Core