//
//  ColliderSystem.hpp
//  EPet
//
//  Created by marina porkhunova on 29.11.2026.
//

#ifndef ColliderSystem_hpp
#define ColliderSystem_hpp

#include "ISystem.hpp"

class ColliderSystem : public ISystem
{
    SYSTEM_BODY(ColliderSystem)
public:
    void OnSystemsLoaded() override;
    void DeInit() override;
    
private:
    void OnSizeSourceChanged(entt::registry& registry, entt::entity entity);
};

#endif /* ColliderSystem_hpp */
