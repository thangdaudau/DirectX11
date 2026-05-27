#include "Entity.h"

namespace Core
{
//

Entity::Entity(Scene *owner, entt::entity entityHandle)
    : m_owner(owner), m_entityHandle(entityHandle)
{}

} // namespace Core