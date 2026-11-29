//
//  GrowingSystem.cpp
//  EPet
//
//  Created by marina porkhunova on 18.07.2026.
//

#include "GrowingSystem.hpp"

#include "HM_StatesComponents.hpp"

#include "Time.hpp"
#include "Game.hpp"
#include "PlayerSave.hpp"
#include "Logger.hpp"

SYSTEM_CPP(GrowingSystem);

bool GrowingSystem::Load()
{
    // need to move it?
    auto playerSave = Game::Instance().GetPlayerSave();
    if(!playerSave || !playerSave->GetData())
    {
        // TODO think about errors. maybe optimize it. some how
        LOG_ERROR("Save data is null. Hamster level not loaded");
        return false;
    }

    int lastAge = 0;
    std::time_t lastUpdate = Time::Instance().GetClockTime();
    auto levelEntity = _registry.create();
    
    if(!GetAttribute(playerSave->GetData(), "level", lastAge, lastUpdate))
    {
        // NEW PLAYER. DOESN'T HAVE A "Level" IN DATA
        _registry.emplace<Empty_Level_OF>(levelEntity);
    }
    
    _registry.emplace<Level>(levelEntity, lastAge, lastUpdate);
    return true;
}


void GrowingSystem::Start()
{
    if(!Load()) {
        return;
    }

    InitState();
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
    _registry.clear<Empty_Level_OF>();
}




