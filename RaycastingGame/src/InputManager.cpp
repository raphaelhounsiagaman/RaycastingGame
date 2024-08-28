#include "InputManager.h"

#include <vector>
#include <SDL.h>

#include "Global.h"

namespace InputManager 
{
	std::vector<SDL_Keycode> key_just_pressed = {};
	std::vector<SDL_Keycode> key_pressed = {};
	std::vector<SDL_Keycode> key_just_released = {};
	std::vector<SDL_Event> active_events = {};

	std::vector<int>::iterator position;

	void initializeInputManager() 
	{
		key_just_pressed.reserve(10);
		key_pressed.reserve(10);
		key_just_released.reserve(10);
		active_events.reserve(10);
	}

	void processInput()
	{
		key_just_pressed.clear();
		key_just_released.clear();
		active_events.clear();

		SDL_Event event;
		while (SDL_PollEvent(&event))
		{
			switch (event.type)
			{
			case SDL_KEYDOWN:
				position = std::find(key_pressed.begin(), key_pressed.end(), event.key.keysym.sym);
				if (position == key_pressed.end()) { 
					key_just_pressed.push_back(event.key.keysym.sym);
					key_pressed.push_back(event.key.keysym.sym);
				}
				break;
			case SDL_KEYUP:
				key_just_released.push_back(event.key.keysym.sym);

				position = std::find(key_pressed.begin(), key_pressed.end(), event.key.keysym.sym);
				if (position != key_pressed.end()) { 
					key_pressed.erase(position);
				}
				break;
			default:
				active_events.push_back(event);
				break;
			}
		}
	}

	SDL_Event isAction(const SDL_EventType& event_type)
	{
		for (const SDL_Event& event : active_events)
			if (event.type == event_type) return event;
		
		SDL_Event empty_event;
		empty_event.type = SDL_FIRSTEVENT;
		return empty_event;
	}

	bool isActionJustPressed(const SDL_Keycode& key)
	{
		position = std::find(key_just_pressed.begin(), key_just_pressed.end(), key);
		if (position != key_just_pressed.end())
			return true;
		return false;
	}

	bool isActionPressed(const SDL_Keycode& key)
	{
		position = std::find(key_pressed.begin(), key_pressed.end(), key);
		if (position != key_pressed.end())
			return true;
		return false;
	}

	bool isActionJustReleased(const SDL_Keycode& key)
	{
		position = std::find(key_just_released.begin(), key_just_released.end(), key);
		if (position != key_just_released.end())
			return true;
		return false;
	}
}
