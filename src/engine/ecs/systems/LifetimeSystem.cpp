//
//  LifetimeSystem.cpp
//  EPet
//
//  Created by marina porkhunova on 08.12.2026.
//

#include "LifetimeSystem.hpp"

#include "TimeComponents.hpp"

SYSTEM_CPP(LifetimeSystem);

void LifetimeSystem::Update(double dt)
{
    for(auto [entity, lifetime] : _registry.view<Lifetime>().each())
    {
        lifetime.timeLeft -= dt;
        if(lifetime.timeLeft <= 0.0) {
            _registry.destroy(entity);
        }
    }
}
