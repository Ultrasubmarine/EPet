//
//  Window.cpp
//  Labirint
//
//  Created by marina porkhunova on 18.02.2023.
//

#include <stdio.h>
#include "SDLWindow.h"
#include "SDL2/SDL.h"

#include "Input.hpp"
#include "Logger.hpp"

SDLWindow::SDLWindow()
{
}

SDLWindow::~SDLWindow()
{
    DestroyWindow();
}

void* SDLWindow::CreateWindow(int width, int height, const char *title)
{
    if(SDL_Init(SDL_INIT_EVERYTHING ^ SDL_INIT_AUDIO))
    {
        LOG_ERROR("SDL_Init failed: " << SDL_GetError());
        return nullptr;
    }
    
    _window = SDL_CreateWindow(title,
                     SDL_WINDOWPOS_UNDEFINED,
                     SDL_WINDOWPOS_UNDEFINED,
                     width, height,
                     SDL_WINDOW_RESIZABLE);
    if(!_window)
    {
        LOG_ERROR("SDL_CreateWindow failed: " << SDL_GetError());
        return nullptr;
    
    }
    LOG_MESSAGE("Window created");
    return _window;
}

void SDLWindow::DestroyWindow()
{
    if(_window)
    {
        SDL_DestroyWindow(_window);
        _window = nullptr;
        SDL_Quit();
    }
}

void SDLWindow::HandleEvent()
{
    SDL_Event event;
    while(SDL_PollEvent(&event))
    {
        switch (event.type)
        {
            case SDL_QUIT:
                _closeRequested = true;
                break;
            case SDL_KEYDOWN:
            case SDL_KEYUP:
            {
                if(event.key.repeat) {
                    break;
                }
                auto keyCode = static_cast<KeyCode>(event.key.keysym.sym);
                auto state = event.type == SDL_KEYDOWN ? KeyState::Pressed : KeyState::Released;
                Input::Instance().AddInput(KeyEvent{keyCode, state});
                break;
            }
            case SDL_MOUSEBUTTONDOWN:
            case SDL_MOUSEBUTTONUP:
            {
                MouseButton button;
                switch(event.button.button)
                {
                    case SDL_BUTTON_LEFT:   button = MouseButton::Left; break;
                    case SDL_BUTTON_RIGHT:  button = MouseButton::Right; break;
                    case SDL_BUTTON_MIDDLE: button = MouseButton::Middle; break;
                    default: continue; // other buttons are not supported
                }
                auto state = event.type == SDL_MOUSEBUTTONDOWN ? KeyState::Pressed : KeyState::Released;
                Input::Instance().AddInput(MouseButtonEvent{IPoint(event.button.x, event.button.y), button, state});
                break;
            }
        }
    }
}

int SDLWindow::GetHeight() const
{
    return SDL_GetWindowSurface(_window)->w;
}

int SDLWindow::GetWidth() const
{
    return SDL_GetWindowSurface(_window)->h;
}

bool SDLWindow::IsWindowExist() const
{
    return _window != nullptr;
}
