//
//  PoopDebugSystem.hpp
//  EPet
//
//  Created by marina porkhunova on 10.12.2026.
//

#ifndef PoopDebugSystem_hpp
#define PoopDebugSystem_hpp

#include "ISystem.hpp"

/// debug only: key P adds one poop
class PoopDebugSystem : public ISystem
{
    SYSTEM_BODY(PoopDebugSystem)
public:
    void Update(double dt) override;
    
private:
    void AddPoop();
};

#endif /* PoopDebugSystem_hpp */
