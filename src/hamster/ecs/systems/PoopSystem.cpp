//
//  PoopSystem.cpp
//  EPet
//
//  Created by marina porkhunova on 29.11.2026.
//

#include "PoopSystem.hpp"

#include <algorithm>

#include "CommonComponents.hpp"
#include "ColliderComponents.hpp"

#include "Time.hpp"
#include "Game.hpp"
#include "PlayerSave.hpp"
#include "Logger.hpp"

SYSTEM_CPP(PoopSystem);

namespace {
    constexpr std::time_t POOP_DURATION = 60 * 60 * 3; /// in seconds
    constexpr int POOP_LAYER = 5;
    
    /// spawn zone on the floor, left from hamster. Bottom center of poop
    constexpr int SPAWN_MIN_X = 20;
    constexpr int SPAWN_MAX_X = 110;
    constexpr int SPAWN_MIN_Y = 130;
    constexpr int SPAWN_MAX_Y = 230;
}

bool PoopSystem::Load()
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
    
    for(int i = 0; i < count; i++) {
        SpawnPoop();
    }
    return true;
}

void PoopSystem::SpawnPoop()
{
    std::uniform_int_distribution<int> x(SPAWN_MIN_X, SPAWN_MAX_X);
    std::uniform_int_distribution<int> y(SPAWN_MIN_Y, SPAWN_MAX_Y);
    
    auto entity = _registry.create();
    _registry.emplace<Poop>(entity);
    _registry.emplace<Transform>(entity, IPoint(x(_random), y(_random)));
    _registry.emplace<Pivot>(entity, Pivot::BottomCenter);
    _registry.emplace_or_replace<Sorting>(entity, POOP_LAYER);
    _registry.emplace<Image>(entity, "Poop");
    _registry.emplace<RendererObject>(entity);
    _registry.emplace<Collider>(entity);
}

void PoopSystem::Start()
{
    if(!Load()) {
        return;
    }
    
    InitState();
}

void PoopSystem::Update(double dt)
{
    _registry.clear<PoopChanged_OF>();
    
    UpdateState();
}

void PoopSystem::ApplyStep(const std::time_t updateTime)
{
    for(auto [entity, poop] : _registry.view<PoopCount>().each())
    {
        poop.value++;
        poop.lastUpdate = updateTime;
        _registry.emplace_or_replace<PoopChanged_OF>(entity);
        
        SpawnPoop();
        LOG_MESSAGE("Poop spawned. Count [" << poop.value << "]");
    }
}

std::time_t PoopSystem::GetLastUpdate() const
{
    for(auto [entity, poop] : _registry.view<PoopCount>().each())
    {
        return poop.lastUpdate;
    }
    return 0;
}

std::time_t PoopSystem::GetDuration() const
{
    return POOP_DURATION;
}

bool PoopSystem::IsPossibleToChange() const
{
    for(auto [entity, poop] : _registry.view<PoopCount>().each())
    {
        return poop.value < MAX_POOP_COUNT;
    }
    return false;
}
