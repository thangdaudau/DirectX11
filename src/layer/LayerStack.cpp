#include "LayerStack.h"

namespace Core
{
//

LayerStack::~LayerStack()
{
    // Khi Stack chết, Layer chết theo.
    // Nhưng trước khi chết phải trăng trối (Detach)
    for (auto& layer : m_Layers)
    {
        layer->OnDetach();
    }
}

void LayerStack::PushLayer(Scope<Layer> layer)
{
    layer->OnAttach();
    m_Layers.emplace(m_Layers.begin() + m_LayerInsertIndex, std::move(layer));
    m_LayerInsertIndex++;
}

void LayerStack::PushOverlay(Scope<Layer> overlay)
{
    overlay->OnAttach();
    m_Layers.emplace_back(std::move(overlay));
}

void LayerStack::PopLayer(Layer* layer)
{
    // Tìm Scope nào đang giữ cái pointer này
    auto it = std::find_if(m_Layers.begin(), m_Layers.begin() + m_LayerInsertIndex, 
        [layer](const Scope<Layer>& ptr) { return ptr.get() == layer; });

    if (it != m_Layers.begin() + m_LayerInsertIndex)
    {
        (*it)->OnDetach();
        m_Layers.erase(it); // Layer bị delete tại đây
        m_LayerInsertIndex--;
    }
}

void LayerStack::PopOverlay(Layer* overlay)
{
    auto it = std::find_if(m_Layers.begin() + m_LayerInsertIndex, m_Layers.end(), 
        [overlay](const Scope<Layer>& ptr) { return ptr.get() == overlay; });

    if (it != m_Layers.end())
    {
        (*it)->OnDetach();
        m_Layers.erase(it); // Layer bị delete tại đây
    }
}

} // namespace Core
