//
//  ColliderComponents.cpp
//  EPet
//
//  Created by marina porkhunova on 30.11.2026.
//

#include "ColliderComponents.hpp"

#include "Logger.hpp"
#include "JsonUtils.hpp"
#include "PointJSON.hpp"

void Collider::SetSize(entt::registry& registry, entt::entity entity, IPoint size)
{
    auto* collider = registry.try_get<Collider>(entity);
    if(!collider)
    {
        LOG_ERROR("Collider not found. Size [" << size.x << ", " << size.y << "] not set");
        return;
    }
    
    collider->source = ColliderSizeSource::Custom;
    collider->size = size;
}

Collider Collider::Load(const json& data)
{
    Collider obj;
    if(ReadOptionalValue<Point<int>>(data, "/size", obj.size)) {
        obj.source = ColliderSizeSource::Custom;
    }
    return obj;
}

void Collider::Save(const Collider& obj, json& data)
{
    if(obj.source == ColliderSizeSource::Custom) {
        WriteValue<Point<int>>(data, "/size", obj.size);
    }
}
