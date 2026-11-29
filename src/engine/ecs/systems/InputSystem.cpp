//
//  InputSystem.cpp
//  EPet
//
//  Created by marina porkhunova on 29.11.2026.
//

#include "InputSystem.hpp"
#include "InputComponents.hpp"

#include "Input.hpp"
#include "Logger.hpp"

SYSTEM_CPP(InputSystem);

void InputSystem::Update(double dt)
{
    DeleteOldEvents();
    
    for(const auto& event : Input::Instance().GetEvents())
    {
        SpawnEvent(event);
    }
}

void InputSystem::DeleteOldEvents()
{
    auto events = _registry.view<InputEvent_OF>();
    _registry.destroy(events.begin(), events.end());
}

void InputSystem::SpawnEvent(const InputEvent& event)
{
    auto entity = _registry.create();
    _registry.emplace<InputEvent_OF>(entity);
    
    std::visit([&](const auto& e) {
        using T = std::decay_t<decltype(e)>;
        _registry.emplace<T>(entity, e);
        LogEvent(e);
    }, event);
}

// TODO: debug only
void InputSystem::LogEvent(const KeyEvent& event) const
{
    LOG_MESSAGE("Key [" << ToString(event.code) << "] state [" << ToString(event.state) << "]");
}

void InputSystem::LogEvent(const MouseButtonEvent& event) const
{
    LOG_MESSAGE("Mouse button [" << ToString(event.button) << "] state [" << ToString(event.state) << "] position [" << event.position.x << ", " << event.position.y << "]");
}
