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

#include "Time.hpp"
#include "Logger.hpp"

SYSTEM_CPP(PoopClearingSystem);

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
