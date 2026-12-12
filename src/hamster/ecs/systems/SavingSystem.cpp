//
//  SavingSystem.cpp
//  EPet
//
//  Created by marina porkhunova on 2.08.2026.
//

#include "SavingSystem.hpp"

#include "HM_StatesComponents.hpp"

#include "Game.hpp"
#include "PlayerSave.hpp"
#include "Logger.hpp"

SYSTEM_CPP(SavingSystem);

namespace {
    constexpr const char* LEVEL_KEY = "level";
    constexpr const char* POOP_KEY = "poop";
}

void SavingSystem::OnSystemsLoaded()
{
    _playerSave = Game::Instance().GetPlayerSave();
    if(!_playerSave || !_playerSave->GetData())
    {
        // TODO think about errors. maybe optimize it. some how
        LOG_ERROR("Save data is null. States not loaded");
        return;
    }
    
    // only data components: systems below in the list are not subscribed yet
    LoadLevel();
    LoadPoop();
}

void SavingSystem::Start()
{
    // states could be created or changed in OnComponentsLoaded()
    SaveChangedStates();
}

void SavingSystem::Update(double dt)
{
    SaveChangedStates();
}

void SavingSystem::DeInit()
{
    SaveAllStates();
}

// LEVEL
void SavingSystem::LoadLevel()
{
    int value = 0;
    std::time_t lastUpdate = 0;
    if(GetAttribute(_playerSave->GetData(), LEVEL_KEY, value, lastUpdate)) {
        _registry.emplace<Level>(_registry.create(), value, lastUpdate);
    }
}

void SavingSystem::SaveLevel(const Level& level)
{
    SetAttribute(_playerSave->GetData(), LEVEL_KEY, level.value, level.lastUpdate);
}

// POOP
void SavingSystem::LoadPoop()
{
    int value = 0;
    std::time_t lastUpdate = 0;
    if(GetAttribute(_playerSave->GetData(), POOP_KEY, value, lastUpdate)) {
        _registry.emplace<PoopCount>(_registry.create(), value, lastUpdate);
    }
}

void SavingSystem::SavePoop(const PoopCount& poop)
{
    SetAttribute(_playerSave->GetData(), POOP_KEY, poop.value, poop.lastUpdate);
}

// SAVE
void SavingSystem::SaveChangedStates()
{
    if(!_playerSave || !_playerSave->GetData()) {
        return;
    }
    
    bool dirty = false;
    for(auto [ent, level] : _registry.view<Level, LevelChanged_OF>().each())
    {
        SaveLevel(level);
        dirty = true;
    }
    for(auto [ent, poop] : _registry.view<PoopCount, PoopChanged_OF>().each())
    {
        SavePoop(poop);
        dirty = true;
    }
    
    if(dirty && !_playerSave->Save()) {
        LOG_ERROR("Failed to write save file");
    }
}

void SavingSystem::SaveAllStates()
{
    if(!_playerSave || !_playerSave->GetData()) {
        return;
    }
    
    for(auto [ent, level] : _registry.view<Level>().each()) {
        SaveLevel(level);
    }
    for(auto [ent, poop] : _registry.view<PoopCount>().each()) {
        SavePoop(poop);
    }
    
    if(!_playerSave->Save())
    {
        LOG_ERROR("Failed to write save file. States not saved on exit");
        return;
    }
    LOG_MESSAGE("States saved on exit");
}
