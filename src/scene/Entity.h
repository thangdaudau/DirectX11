#pragma once

#include "Components.h"
#include "Scene.h"

namespace Core
{

class Entity
{
public:
    Entity(Scene* owner, entt::entity entityHandle);

    template<typename T, typename... Args>
    [[nodiscard]] T& AddComponent(Args&&... args)
    {
        CORE_ASSERT(!HasComponent<T>(), "Entity already has {}!", Core::GetTypeName<T>());
        T& component = m_owner->m_registry.emplace<T>(m_entityHandle, std::forward<Args>(args)...);
        return component;
    }

    template<typename T>
    [[nodiscard]] T& GetComponent()
    {
        CORE_ASSERT(HasComponent<T>(), "Entity does not have {}!", Core::GetTypeName<T>());
        return m_owner->m_registry.get<T>(m_entityHandle);
    }

    template<typename T>
    bool HasComponent() const {
        return m_owner->m_registry.all_of<T>(m_entityHandle);
    }

private:
    entt::entity m_entityHandle = entt::null;
    Scene* m_owner;
};

} // namespace Core