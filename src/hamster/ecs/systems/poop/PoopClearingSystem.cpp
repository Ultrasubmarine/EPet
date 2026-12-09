//
//  PoopClearingSystem.cpp
//  EPet
//
//  Created by marina porkhunova on 07.12.2026.
//

#include "PoopClearingSystem.hpp"
#include "PoopStateSystem.hpp"

#include "HM_StatesComponents.hpp"
#include "ColliderComponents.hpp"
#include "CommonComponents.hpp"
#include "TimeComponents.hpp"
#include "HM_SortingUtils.hpp"

#include "Time.hpp"
#include "Logger.hpp"

SYSTEM_CPP(PoopClearingSystem);

namespace {
    constexpr int FX_LAYER = 5;
    constexpr double FX_LIFETIME = 0.2; /// in seconds
    const std::string FX_IMAGE = "PoopFX/Poop_fx - 1";
}

void PoopClearingSystem::Update(double dt)
{
    for(auto [entity, hit] : _registry.view<Poop, ColliderHit_OF>().each())
    {
        if(hit.Has(ColliderHit_OF::Reason::Click)) {
            Clear(entity);
        }
    }
}

void PoopClearingSystem::Clear(entt::entity poop)
{
    if(auto* transform = _registry.try_get<Transform>(poop)) {
        SpawnFX(transform->position);
    }
    _registry.destroy(poop);
    
    for(auto [entity, count] : _registry.view<PoopCount>().each())
    {
        if(count.value <= 0)
        {
            LOG_WARNING("Poop count [" << count.value << "] is already zero. Skipped");
            return;
        }
        
        // timer was stopped on max: next poop - full duration from now
        if(count.value >= MAX_POOP_COUNT) {
            count.lastUpdate = Time::Instance().GetClockTime();
        }
        
        count.value--;
        _registry.emplace_or_replace<PoopChanged_OF>(entity);
        LOG_MESSAGE("Poop cleared. Count [" << count.value << "]");
        return;
    }
    
    LOG_ERROR("PoopCount not found. Poop count not changed");
}

void PoopClearingSystem::SpawnFX(IPoint position)
{
    auto entity = _registry.create();
    _registry.emplace<Transform>(entity, position);
    _registry.emplace<Pivot>(entity, Pivot::BottomCenter);
    _registry.emplace_or_replace<Sorting>(entity, LayerByY(FX_LAYER, position.y));
    _registry.emplace<Image>(entity, FX_IMAGE);
    _registry.emplace<RendererObject>(entity);
    _registry.emplace<Lifetime>(entity, FX_LIFETIME);
}
