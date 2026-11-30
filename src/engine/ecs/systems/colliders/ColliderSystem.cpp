//
//  ColliderSystem.cpp
//  EPet
//
//  Created by marina porkhunova on 29.11.2026.
//

#include "ColliderSystem.hpp"
#include "CommonComponents.hpp"
#include "ColliderComponents.hpp"

#include "Texture.hpp"
#include "Logger.hpp"

SYSTEM_CPP(ColliderSystem);

void ColliderSystem::OnSystemsLoaded()
{
    _registry.on_construct<Collider>().connect<&ColliderSystem::OnSizeSourceChanged>(this);
    _registry.on_update<RendererObject>().connect<&ColliderSystem::OnSizeSourceChanged>(this);
}

void ColliderSystem::DeInit()
{
    _registry.on_construct<Collider>().disconnect<&ColliderSystem::OnSizeSourceChanged>(this);
    _registry.on_update<RendererObject>().disconnect<&ColliderSystem::OnSizeSourceChanged>(this);
}

void ColliderSystem::OnSizeSourceChanged(entt::registry& registry, entt::entity entity)
{
    auto* collider = _registry.try_get<Collider>(entity);
    if(!collider || collider->source != ColliderSizeSource::RendererObject) {
        return;
    }
    
    const auto* rObj = _registry.try_get<RendererObject>(entity);
    const IPoint size = (rObj && rObj->GetTexture()) ? rObj->GetTexture()->size : IPoint(0, 0);
    
    if(collider->size == size) {
        return;
    }
    
    collider->size = size;
    LOG_MESSAGE("Collider size [" << size.x << ", " << size.y << "] set");
}
