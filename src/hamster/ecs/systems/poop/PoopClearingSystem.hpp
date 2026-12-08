//
//  PoopClearingSystem.hpp
//  EPet
//
//  Created by marina porkhunova on 07.12.2026.
//

#ifndef PoopClearingSystem_hpp
#define PoopClearingSystem_hpp

#include "ISystem.hpp"
#include "Point.h"

class PoopClearingSystem : public ISystem
{
    SYSTEM_BODY(PoopClearingSystem)
public:
    void Update(double dt) override;
    
private:
    void Clear(entt::entity poop);
    void SpawnFX(IPoint position);
};

#endif /* PoopClearingSystem_hpp */
