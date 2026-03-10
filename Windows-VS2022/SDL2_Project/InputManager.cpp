#include "InputManager.hpp"

InputManager::InputManager()
{
    keyStates = nullptr;
    quit = false;
}

void InputManager::init()
{
    // Track Keystates array
    keyStates = SDL_GetKeyboardState(NULL);
}

InputManager::~InputManager()
{
    keyStates = nullptr;
}

bool InputManager::isWindowClosedEvent()
{
    return quit;
}

float InputManager::getHorizontalInput()
{
    if (keyStates[SDLK_RIGHT] == 1)
        return 1.0f;
    else
    {
        if (keyStates[SDLK_LEFT] == 1)
            return -1.0f;
        else
            return 0.0f;
    }
}

float InputManager::getVerticalInput()
{
    if (keyStates[SDLK_UP] == 1)
        return -1.0f;
    else
    {
        if (keyStates[SDLK_DOWN] == 1)
            return 1.0f;
        else
            return 0.0f;
    }
}

void InputManager::update()
{
    if (SDL_PollEvent(&event))  // test for events
    {
        switch (event.type)
        {
            case SDL_QUIT:
                quit = true;
            break;
        }
    }
}