//
//  PoopStateSystem.cpp
//  EPet
//
//  Created by marina porkhunova on 29.11.2026.
//

#include "PoopStateSystem.hpp"

#include <algorithm>

#include "Time.hpp"
#include "Game.hpp"
#include "PlayerSave.hpp"
#include "Logger.hpp"

SYSTEM_CPP(PoopStateSystem);

namespace {
    constexpr std::time_t POOP_DURATION = 60 * 60 * 3; /// in seconds
}

bool PoopStateSystem::Load()
{
    auto playerSave = Game::Instance().GetPlayerSave();
    if(!playerSave || !playerSave->GetData())
    {
        LOG_ERROR("Save data is null. Poop not loaded");
        return false;
    }
    
    int count = 0;
    std::time_t lastUpdate = Time::Instance().GetClockTime();
    auto entity = _registry.create();
    
    const bool found = GetAttribute(playerSave->GetData(), "poop", count, lastUpdate);
    
    bool needSave = !found; // new player: save initial state
    if(const int clamped = std::clamp(count, 0, MAX_POOP_COUNT); clamped != count)
    {
        LOG_WARNING("Poop count [" << count << "] out of range. Use [" << clamped << "]");
        count = clamped;
        needSave = true;
    }
    
    _registry.emplace<PoopCount>(entity, count, lastUpdate);
    if(needSave) {
        _registry.emplace<PoopChanged_OF>(entity);
    }
    return true;
}

void PoopStateSystem::OnComponentsLoaded()
{
    if(!Load()) {
        return;
    }
    
    InitState();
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
