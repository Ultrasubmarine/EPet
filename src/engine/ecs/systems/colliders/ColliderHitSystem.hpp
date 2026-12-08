//
//  ColliderHitSystem.hpp
//  EPet
//
//  Created by marina porkhunova on 29.11.2026.
//

#ifndef ColliderHitSystem_hpp
#define ColliderHitSystem_hpp

#include <array>

#include "ISystem.hpp"
#include "InputComponents.hpp"
#include "ColliderComponents.hpp"

class ColliderHitSystem : public ISystem
{
    SYSTEM_BODY(ColliderHitSystem)
public:
    void Update(double dt) override;
    
private:
    void HandleMouseEvent(const MouseButtonEvent& event);
    void AddHit(entt::entity entity, MouseButton button, ColliderHit_OF::Reason reason);
    
    entt::entity FindTopCollider(IPoint point) const; /// entt::null - if nothing found
    bool Contains(entt::entity entity, IPoint point) const;
    
    std::array<entt::entity, 3> _pressedTargets{entt::null, entt::null, entt::null}; /// 3 - count of MouseButton (Left, Right, Middle). Pressed target per button
};

#endif /* ColliderHitSystem_hpp */
