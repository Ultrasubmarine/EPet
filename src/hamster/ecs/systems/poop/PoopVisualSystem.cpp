//
//  PoopVisualSystem.cpp
//  EPet
//
//  Created by marina porkhunova on 08.12.2026.
//

#include "PoopVisualSystem.hpp"

#include "HM_StatesComponents.hpp"
#include "CommonComponents.hpp"
#include "ColliderComponents.hpp"
#include "HM_SortingUtils.hpp"

#include "Game.hpp"
#include "ResourceManager.hpp"
#include "Animation.hpp"

#include "Logger.hpp"

SYSTEM_CPP(PoopVisualSystem);

namespace {
    constexpr int POOP_LAYER = 5;
    const std::string POOP_ANIMATION = "Poop_idle";
    const std::string POOP_FIRST_FRAME = "Poop_idle/Poop - 1";
    
    /// spawn zone on the floor, left from hamster. Bottom center of poop
    constexpr int SPAWN_MIN_X = 20;
    constexpr int SPAWN_MAX_X = 110;
    constexpr int SPAWN_MIN_Y = 130;
    constexpr int SPAWN_MAX_Y = 230;
}

void PoopVisualSystem::Start()
{
    SyncPoops();
}

void PoopVisualSystem::Update(double dt)
{
    if(_registry.view<PoopChanged_OF>().empty()) {
        return;
    }
    SyncPoops();
}

void PoopVisualSystem::SyncPoops()
{
    for(auto [entity, count] : _registry.view<PoopCount>().each())
    {
        const int shown = static_cast<int>(_registry.view<Poop>().size());
        if(shown > count.value)
        {
            LOG_WARNING("Poops on scene [" << shown << "] more than count [" << count.value << "]. Skipped");
            return;
        }
        
        for(int i = shown; i < count.value; i++) {
            SpawnPoop();
        }
        return;
    }
}

void PoopVisualSystem::SpawnPoop()
{
    std::uniform_int_distribution<int> x(SPAWN_MIN_X, SPAWN_MAX_X);
    std::uniform_int_distribution<int> y(SPAWN_MIN_Y, SPAWN_MAX_Y);
    
    const IPoint position(x(_random), y(_random));
    
    auto entity = _registry.create();
    _registry.emplace<Poop>(entity);
    _registry.emplace<Transform>(entity, position);
    _registry.emplace<Pivot>(entity, Pivot::BottomCenter);
    _registry.emplace_or_replace<Sorting>(entity, LayerByY(POOP_LAYER, position.y));
    _registry.emplace<Image>(entity, POOP_FIRST_FRAME);
    _registry.emplace<RendererObject>(entity);
    _registry.emplace<Collider>(entity);
    
    auto& animator = _registry.emplace<Animator>(entity);
    animator.resoursesId = POOP_ANIMATION;
    animator.animation = Game::Instance().GetResourceManager()->GetAnimation(POOP_ANIMATION);
    if(animator.animation)
    {
        // random start: poops are not in sync
        std::uniform_real_distribution<double> startTime(0.0, animator.animation->_duration);
        animator.timer = startTime(_random);
    }
}
