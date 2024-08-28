#pragma once

#include <SDL.h>

namespace InputManager
{
	void initializeInputManager();

	void processInput();

	SDL_Event isAction(const SDL_EventType& event_type);
	bool isActionJustPressed(const SDL_Keycode& key);
	bool isActionPressed(const SDL_Keycode& key);
	bool isActionJustReleased(const SDL_Keycode& key);
}
