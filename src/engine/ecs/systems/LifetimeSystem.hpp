//
//  LifetimeSystem.hpp
//  EPet
//
//  Created by marina porkhunova on 08.12.2026.
//

#ifndef LifetimeSystem_hpp
#define LifetimeSystem_hpp

#include "ISystem.hpp"

class LifetimeSystem : public ISystem
{
    SYSTEM_BODY(LifetimeSystem)
public:
    void Update(double dt) override;
};

#endif /* LifetimeSystem_hpp */
