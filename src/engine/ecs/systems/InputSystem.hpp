//
//  InputSystem.hpp
//  EPet
//
//  Created by marina porkhunova on 29.11.2026.
//

#ifndef InputSystem_hpp
#define InputSystem_hpp

#include "ISystem.hpp"
#include "InputEvents.h"

class InputSystem : public ISystem
{
    SYSTEM_BODY(InputSystem)
public:
    void Update(double dt) override;
    
private:
    void DeleteOldEvents();
    void SpawnEvent(const InputEvent& event);
    
    void LogEvent(const KeyEvent& event) const;
    void LogEvent(const MouseButtonEvent& event) const;
};

#endif /* InputSystem_hpp */
