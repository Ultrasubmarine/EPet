//
//  Input.hpp
//  EPet
//
//  Created by marina porkhunova on 12.01.2024.
//

#ifndef Input_hpp
#define Input_hpp

#include <vector>

#include "Singleton.hpp"
#include "InputEvents.h"

#include "EngineSettings.h"

class Input: public Singleton<Input>
{
private:
    std::vector<InputEvent> _eventsPool; /// events of current frame
    std::vector<InputEvent> _buffer; /// collected events for next frame
    
public:
    Input() = default;
    ~Input() = default;
    
    void Update();
    void AddInput(InputEvent event);
    
    const std::vector<InputEvent>& GetEvents() const { return _eventsPool;};
};
#endif /* Input_hpp */
