#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

#include <SDL.h>
#include <SDL_image.h>

#include "Global.h"
#include "InputManager.h"
#include "Player.h"
#include "Stripe.h"
#include "Block.h"

// Function Declarations
bool initializeWindow();
void initializeGame();
void update(const double& delta);
void render();
void deinitializeWindow();

// Variables
SDL_Window* window = nullptr;
SDL_Renderer* renderer = nullptr;

bool game_running = true;
bool fullscreen = false;

Player player{20, 20.5};

int main(int argc, char* args[])
{
	if (initializeWindow() != true)
	{
		LOG("Error doing one of these tasks:\n  initializing SDL\n  Creating the Window\n  Creating the Renderer\n  Initializing SDL_image\n \nPress enter, to exit Application...");
		std::cin.get();
		return EXIT_FAILURE;
	}
	
	initializeGame();
	
	unsigned long long int old_time = 0, new_time = 0;
	while (game_running)
	{
		new_time = SDL_GetTicks64();
		double delta = double(new_time - old_time) / 1000.f;
		old_time = new_time;
		
		InputManager::processInput();

		update(delta);
		
		render();
	}

	deinitializeWindow();
	return EXIT_SUCCESS;
}

bool initializeWindow()
{
	if (SDL_Init(SDL_INIT_EVERYTHING) != 0) return false;

	window = SDL_CreateWindow("Game Window (literally)", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT, fullscreen * SDL_WINDOW_FULLSCREEN_DESKTOP);
	if (window == nullptr) return false;

	renderer = SDL_CreateRenderer(window, -1, 0);
	if (renderer == nullptr) return false;

	if (!(IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG)) return false;

	return true;
}

void initializeGame()
{
	InputManager::initializeInputManager();
	SDL_SetRelativeMouseMode(SDL_TRUE);

	block_ids =
	{
		Block{SDL_Color{255, 255, 255, 255}, SDL_Color{255, 255, 255, 255}, SDL_Color{255, 255, 255, 255}, SDL_Color{255, 255, 255, 255}}, // ID 0 Will never get used
		Block{SDL_Color{255, 000, 000, 255}, SDL_Color{000, 255, 000, 255}, SDL_Color{000, 000, 255, 255}, SDL_Color{255, 255, 000, 255}, loadTexture(resource_path + "Wall.png", renderer)}, // ID 1
		Block{SDL_Color{255, 255, 255, 255}, SDL_Color{255, 255, 255, 255}, SDL_Color{255, 255, 255, 255}, SDL_Color{255, 255, 255, 255}, loadTexture(resource_path + "Wall2.png", renderer)}, // ID 2
		Block{SDL_Color{255, 000, 000, 255}, SDL_Color{000, 255, 000, 255}, SDL_Color{000, 000, 255, 255}, SDL_Color{255, 255, 000, 255}, loadTexture(resource_path + "testimg.png", renderer), true}, // ID 3
		Block{SDL_Color{255, 255, 255, 255}, SDL_Color{255, 255, 255, 255}, SDL_Color{255, 255, 255, 255}, SDL_Color{255, 255, 255, 255}}, // ID 4
		Block{SDL_Color{255, 255, 255, 255}, SDL_Color{255, 255, 255, 255}, SDL_Color{255, 255, 255, 255}, SDL_Color{255, 255, 255, 255}}, // ID 5
		Block{SDL_Color{255, 255, 255, 255}, SDL_Color{255, 255, 255, 255}, SDL_Color{255, 255, 255, 255}, SDL_Color{255, 255, 255, 255}}, // ID 6
		Block{SDL_Color{255, 255, 255, 255}, SDL_Color{255, 255, 255, 255}, SDL_Color{255, 255, 255, 255}, SDL_Color{255, 255, 255, 255}}, // ID 7
	};

	for (Block& block : block_ids)
	{
		SDL_QueryTexture(block.texture, nullptr, nullptr, &block.texture_width, &block.texture_height);
	}

	
	floor_texture = loadTexture(resource_path + "Floor.png", renderer);

}

void update(const double& delta)
{
	if (InputManager::isAction(SDL_QUIT).type != SDL_FIRSTEVENT)
	{
		game_running = false;
	}
	
	if (InputManager::isActionJustPressed(SDLK_ESCAPE)) 
	{
		SDL_bool isCaptured = SDL_GetRelativeMouseMode();
		SDL_WarpMouseInWindow(window, WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2);

		if (isCaptured == SDL_TRUE) SDL_SetRelativeMouseMode(SDL_FALSE);
		else SDL_SetRelativeMouseMode(SDL_TRUE);
	}

	if (InputManager::isActionPressed(SDLK_w))
		player.move(0, delta);
	if (InputManager::isActionPressed(SDLK_a))
		player.move(90, delta);  
	if (InputManager::isActionPressed(SDLK_s))
		player.move(180, delta);  
	if (InputManager::isActionPressed(SDLK_d))
		player.move(-90, delta);  
	
	SDL_Event mouse_event = InputManager::isAction(SDL_MOUSEMOTION);
	if (mouse_event.type != SDL_FIRSTEVENT && SDL_GetRelativeMouseMode())
	{
		//int x = mouse_event.motion.x; // position of mouse
		//int y = mouse_event.motion.y;
		player.rotate_x((float)mouse_event.motion.xrel);
		player.rotate_y((float)mouse_event.motion.yrel);
	}
}

void render()
{
	SDL_SetRenderDrawColor(renderer, 25, 50, 100, 255);
	SDL_RenderClear(renderer);

	for (int screen_x = 0; screen_x < WINDOW_WIDTH; screen_x++)
	{
		Stripe stripe{screen_x, player, renderer};

		stripe.initSideDist();
		stripe.calculateDDA();
		stripe.calculateHeight();
		stripe.calculateColor();
		stripe.render();
	}

	SDL_RenderPresent(renderer);

}

void deinitializeWindow()
{
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();
}



