//
//  GrowingSystem.cpp
//  EPet
//
//  Created by marina porkhunova on 18.07.2026.
//

#include "GrowingSystem.hpp"

#include "HM_StatesComponents.hpp"

#include "Time.hpp"
#include "Logger.hpp"

SYSTEM_CPP(GrowingSystem);

void GrowingSystem::OnComponentsLoaded()
{
    PrepareLevel();
    InitState();
}

void GrowingSystem::PrepareLevel()
{
    if(!_registry.view<Level>().empty()) {
        return;
    }
    
    // new player
    auto entity = _registry.create();
    _registry.emplace<Level>(entity, 0, Time::Instance().GetClockTime());
    _registry.emplace<LevelChanged_OF>(entity);
    LOG_MESSAGE("Level not found. New level created");
}

void GrowingSystem::ApplyStep(const std::time_t updateTime)
{
    for(auto [ent, level] : _registry.view<Level>().each())
    {
        level.value++;
        level.lastUpdate = updateTime;
  
        _registry.emplace_or_replace<LevelChanged_OF>(ent);
    }
}

std::time_t GrowingSystem::GetLastUpdate() const
{
    for(auto [ent, level] :_registry.view<Level>().each())
    {
        return level.lastUpdate;
    }
    return 0;
}

std::time_t GrowingSystem::GetDuration() const
{
    for(auto [ent, level] :_registry.view<Level>().each())
    {
        switch( level.value){
            // TODO: video only, revert: case 0 -> 60 * 2, no case 1
            case 0:
                return 60 * 60 * 9;
            case 1:
                return 5;
            default:
                return 60 * 60 * 9; // 9 hours
        }
    }
    return 60 * 60 * 9; // 9 hours
}

bool GrowingSystem::IsPossibleToChange() const
{
    for(auto [ent, level] :_registry.view<Level>().each())
    {
        return level.value < MAX_HAMSTER_LEVEL;
    }
    return false;
}

void GrowingSystem::Update(double dt){

    DeleteOneFrameComponent();
    
    UpdateState();
}

void GrowingSystem::DeleteOneFrameComponent()
{
    _registry.clear<LevelChanged_OF>();
}




