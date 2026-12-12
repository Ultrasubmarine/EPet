//
//  PoopDebugSystem.cpp
//  EPet
//
//  Created by marina porkhunova on 10.12.2026.
//

#include "PoopDebugSystem.hpp"
#include "PoopStateSystem.hpp"

#include "HM_StatesComponents.hpp"
#include "InputComponents.hpp"

#include "Logger.hpp"

SYSTEM_CPP(PoopDebugSystem);

void PoopDebugSystem::Update(double dt)
{
    for(auto [entity, key] : _registry.view<KeyEvent, InputEvent_OF>().each())
    {
        if(key.code == KeyCode::P && key.state == KeyState::Pressed) {
            AddPoop();
        }
    }
}

void PoopDebugSystem::AddPoop()
{
    for(auto [entity, count] : _registry.view<PoopCount>().each())
    {
        if(count.value >= MAX_POOP_COUNT)
        {
            LOG_WARNING("Poop count [" << count.value << "] is already max. Debug poop skipped");
            return;
        }
        
        count.value++;
        _registry.emplace_or_replace<PoopChanged_OF>(entity);
        LOG_MESSAGE("Debug poop added. Count [" << count.value << "]");
        return;
    }
    
    LOG_ERROR("PoopCount not found. Debug poop not added");
}
