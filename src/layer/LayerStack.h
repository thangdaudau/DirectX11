#pragma once

#include "Layer.h"

namespace Core
{


class LayerStack
{
public:
    LayerStack() = default;
    ~LayerStack();

    void PushLayer(std::unique_ptr<Layer> layer);
    void PushOverlay(std::unique_ptr<Layer> overlay);
    
    // Pop sẽ tìm và... HỦY DIỆT luôn Layer đó
    void PopLayer(Layer* layer);
    void PopOverlay(Layer* overlay);

    // Iterator giờ sẽ trả về std::unique_ptr<Layer>
    std::vector<std::unique_ptr<Layer>>::iterator begin() { return m_Layers.begin(); }
    std::vector<std::unique_ptr<Layer>>::iterator end() { return m_Layers.end(); }
    std::vector<std::unique_ptr<Layer>>::reverse_iterator rbegin() { return m_Layers.rbegin(); }
    std::vector<std::unique_ptr<Layer>>::reverse_iterator rend() { return m_Layers.rend(); }

    std::vector<std::unique_ptr<Layer>>::const_iterator begin() const { return m_Layers.begin(); }
    std::vector<std::unique_ptr<Layer>>::const_iterator end() const { return m_Layers.end(); }

private:
    std::vector<std::unique_ptr<Layer>> m_Layers; // <-- Thay đổi ở đây
    unsigned int m_LayerInsertIndex = 0;
};

} // namespace Core