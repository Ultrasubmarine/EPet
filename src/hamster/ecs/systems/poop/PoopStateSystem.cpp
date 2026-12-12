//
//  PoopStateSystem.cpp
//  EPet
//
//  Created by marina porkhunova on 29.11.2026.
//

#include "PoopStateSystem.hpp"

#include <algorithm>

#include "Time.hpp"
#include "Logger.hpp"

SYSTEM_CPP(PoopStateSystem);

namespace {
    constexpr std::time_t POOP_DURATION = 60 * 60 * 3; /// in seconds
}

void PoopStateSystem::OnComponentsLoaded()
{
    PreparePoopCount();
    InitState();
}

void PoopStateSystem::PreparePoopCount()
{
    for(auto [entity, count] : _registry.view<PoopCount>().each())
    {
        if(const int clamped = std::clamp(count.value, 0, MAX_POOP_COUNT); clamped != count.value)
        {
            LOG_WARNING("Poop count [" << count.value << "] out of range. Use [" << clamped << "]");
            count.value = clamped;
            _registry.emplace_or_replace<PoopChanged_OF>(entity);
        }
        return;
    }
    
    // new player
    auto entity = _registry.create();
    _registry.emplace<PoopCount>(entity, 0, Time::Instance().GetClockTime());
    _registry.emplace<PoopChanged_OF>(entity);
    LOG_MESSAGE("Poop count not found. New count created");
}

void PoopStateSystem::Update(double dt)
{
    _registry.clear<PoopChanged_OF>();
    
    UpdateState();
}

void PoopStateSystem::ApplyStep(const std::time_t updateTime)
{
    for(auto [entity, poop] : _registry.view<PoopCount>().each())
    {
        poop.value++;
        poop.lastUpdate = updateTime;
        _registry.emplace_or_replace<PoopChanged_OF>(entity);
        
        LOG_MESSAGE("Poop added. Count [" << poop.value << "]");
    }
}

std::time_t PoopStateSystem::GetLastUpdate() const
{
    for(auto [entity, poop] : _registry.view<PoopCount>().each())
    {
        return poop.lastUpdate;
    }
    return 0;
}

std::time_t PoopStateSystem::GetDuration() const
{
    return POOP_DURATION;
}

bool PoopStateSystem::IsPossibleToChange() const
{
    for(auto [entity, poop] : _registry.view<PoopCount>().each())
    {
        return poop.value < MAX_POOP_COUNT;
    }
    return false;
}
