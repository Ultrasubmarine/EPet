//
//  ColliderHitSystem.cpp
//  EPet
//
//  Created by marina porkhunova on 29.11.2026.
//

#include "ColliderHitSystem.hpp"
#include "CommonComponents.hpp"

#include <cmath>

#include "Logger.hpp"

SYSTEM_CPP(ColliderHitSystem);

void ColliderHitSystem::Update(double dt)
{
    _registry.clear<ColliderHit_OF>();
    
    for(auto [entity, event] : _registry.view<MouseButtonEvent>().each())
    {
        HandleMouseEvent(event);
    }
}

void ColliderHitSystem::HandleMouseEvent(const MouseButtonEvent& event)
{
    auto& pressedTarget = _pressedTargets[static_cast<size_t>(event.button)];
    const auto target = FindTopCollider(event.position);
    
    if(event.state == KeyState::Pressed)
    {
        pressedTarget = target;
        if(target != entt::null) {
            AddHit(target, event.button, ColliderHit_OF::Reason::Pressed);
        }
        return;
    }
    
    // event.state == KeyState::Released 
    if(target != entt::null)
    {
        AddHit(target, event.button, ColliderHit_OF::Reason::Released);
        if(target == pressedTarget) {
            AddHit(target, event.button, ColliderHit_OF::Reason::Click);
        }
    }
    pressedTarget = entt::null;
}

void ColliderHitSystem::AddHit(entt::entity entity, MouseButton button, ColliderHit_OF::Reason reason)
{
    auto& hit = _registry.get_or_emplace<ColliderHit_OF>(entity);
    hit.button = button;
    hit.Add(reason);
    
    // TODO: debug only
    LOG_MESSAGE("Collider hit. Entity [" << entt::to_integral(entity) << "] button [" << ToString(button) << "] reason [" << ToString(reason) << "]");
}

entt::entity ColliderHitSystem::FindTopCollider(IPoint point) const
{
    // reverse render order: the last drawn is on top
    const entt::sparse_set& sorted = _registry.storage<Sorting>();
    for(auto it = sorted.rbegin(), last = sorted.rend(); it != last; ++it)
    {
        if(Contains(*it, point)) {
            return *it;
        }
    }
    
    // colliders without Sorting have the lowest priority
    for(auto [entity, collider] : _registry.view<Collider>(entt::exclude<Sorting>).each())
    {
        if(Contains(entity, point)) {
            return entity;
        }
    }
    return entt::null;
}

bool ColliderHitSystem::Contains(entt::entity entity, IPoint point) const
{
    const auto* collider = _registry.try_get<Collider>(entity);
    const auto* transform = _registry.try_get<Transform>(entity);
    if(!collider || !transform) {
        return false;
    }
    
    const auto* pivot = _registry.try_get<Pivot>(entity);
    const auto pivotPoint = pivot ? pivot->point : Pivot::TopLeft;
    const auto size = collider->GetSize();
    
    // same as in SDLRender::Draw
    const int minX = transform->position.x - static_cast<int>(std::lround(size.x * pivotPoint.x));
    const int minY = transform->position.y - static_cast<int>(std::lround(size.y * pivotPoint.y));
    
    return point.x >= minX && point.x < minX + size.x
        && point.y >= minY && point.y < minY + size.y;
}
