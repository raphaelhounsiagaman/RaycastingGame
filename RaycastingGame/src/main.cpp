#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

#include <SDL.h>
#include <SDL_image.h>
#include <SDL_ttf.h>

#include "Utils.h"
#include "Global.h"
#include "InputManager.h"
#include "Player.h"
#include "Stripe.h"
#include "GND_Stripe.h"
#include "Block.h"

// Function Declarations
bool initializeApplication();
void initializeGame();
void update(const double& delta);
void render(const double& delta);
void deinitializeWindow();

// Variables
SDL_Window* window = nullptr;
SDL_Renderer* renderer = nullptr;

bool game_running = true;
bool fullscreen = false;
bool calc_changed = false;

Player player{1.5, 1.5};

std::vector<double> deltas = {};



int main(int argc, char* args[])
{


	if (initializeApplication() != true)
	{
		printf("Error when initializing the Application!\n \nPress Enter to exit Application...");
		std::cin.get();
		return EXIT_FAILURE;
	}
	
	// for precise delta calculations
	Uint64 frequency = SDL_GetPerformanceFrequency();
	Uint64 previousCounter = SDL_GetPerformanceCounter();

	while (game_running)
	{
		calc_changed = false;
		Uint64 currentCounter = SDL_GetPerformanceCounter();

		// Calculate delta time (in seconds)
		double delta = static_cast<double>(currentCounter - previousCounter) / frequency;
		
		previousCounter = currentCounter;

		InputManager::processInput();

		update(delta);
		
		render(delta);
	}

	deinitializeWindow();
	return EXIT_SUCCESS;
}

bool initializeApplication()
{
	// Initialize SDL2
	if (SDL_Init(SDL_INIT_EVERYTHING) != 0) printf("Error when initializing the SDL2!\n");;

	// Initialize SDL_image
	if (!(IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG)) printf("Error when initializing the SDL_image!\n");;

	// Initialize SDL_ttf
	if (TTF_Init() == -1) printf("Error when initializing the SDL_ttf!\n");;

	window = SDL_CreateWindow("Game Window (literally)", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT, fullscreen * SDL_WINDOW_FULLSCREEN_DESKTOP);
	if (window == nullptr) printf("Error when initializing the Window!\n");;

	renderer = SDL_CreateRenderer(window, -1, 0);
	if (renderer == nullptr) printf("Error when initializing the Renderer!\n");;

	initializeGame();

	return true;
}

void initializeGame()
{
	InputManager::initializeInputManager();
	SDL_SetRelativeMouseMode(SDL_TRUE);
	
	block_ids.reserve(15);

	block_ids.emplace_back(SDL_Color{ 255, 255, 255, 255 }, SDL_Color{ 255, 255, 255, 255 }, SDL_Color{ 255, 255, 255, 255 }, SDL_Color{ 255, 255, 255, 255 });
	block_ids.emplace_back(SDL_Color{ 255, 000, 000, 255 }, SDL_Color{ 000, 255, 000, 255 }, SDL_Color{ 000, 000, 255, 255 }, SDL_Color{ 255, 255, 000, 255 }, Utils::loadTexture(resource_path + "Wall.png", renderer), false); // ID 1
	block_ids.emplace_back(SDL_Color{ 255, 255, 255, 255 }, SDL_Color{ 255, 255, 255, 255 }, SDL_Color{ 255, 255, 255, 255 }, SDL_Color{ 255, 255, 255, 255 }, Utils::loadTexture(resource_path + "Wall2.png", renderer)); // ID 2
	block_ids.emplace_back(SDL_Color{ 255, 000, 000, 255 }, SDL_Color{ 000, 255, 000, 255 }, SDL_Color{ 000, 000, 255, 255 }, SDL_Color{ 255, 255, 000, 255 }, Utils::loadTexture(resource_path + "testimg.png", renderer), true); // ID 3
	block_ids.emplace_back(SDL_Color{ 255, 255, 255, 255 }, SDL_Color{ 255, 255, 255, 255 }, SDL_Color{ 255, 255, 255, 255 }, SDL_Color{ 255, 255, 255, 255 }); // ID 4
	block_ids.emplace_back(SDL_Color{ 255, 255, 255, 255 }, SDL_Color{ 255, 255, 255, 255 }, SDL_Color{ 255, 255, 255, 255 }, SDL_Color{ 255, 255, 255, 255 }); // ID 5
	block_ids.emplace_back(SDL_Color{ 255, 255, 255, 255 }, SDL_Color{ 255, 255, 255, 255 }, SDL_Color{ 255, 255, 255, 255 }, SDL_Color{ 255, 255, 255, 255 }); // ID 6
	block_ids.emplace_back(SDL_Color{ 255, 255, 255, 255 }, SDL_Color{ 255, 255, 255, 255 }, SDL_Color{ 255, 255, 255, 255 }, SDL_Color{ 255, 255, 255, 255 }); // ID 7

	for (Block& block : block_ids)
	{
		if (block.texture == nullptr) continue;

		if (SDL_QueryTexture(block.texture, nullptr, nullptr, &block.texture_width, &block.texture_height) != 0) printf("Error when trying to query information from Texture!\n");
	}

	floor_texture = Utils::loadTexture(resource_path + floor_path, renderer);

	game_map = Utils::loadMap(resource_path + map_path, player);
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
	{
		calc_changed = true;
		player.move(0, delta);
	}
	if (InputManager::isActionPressed(SDLK_a))
	{
		calc_changed = true;
		player.move(90, delta);
	}
	if (InputManager::isActionPressed(SDLK_s))
	{
		calc_changed = true;
		player.move(180, delta);
	}
	if (InputManager::isActionPressed(SDLK_d))
	{
		calc_changed = true;
		player.move(270, delta);
	}
	if (InputManager::isActionJustPressed(SDLK_SPACE)) 
	{
		calc_changed = true;
		game_map = Utils::loadMap(resource_path + "Maps/Map.png", player);
	}

	SDL_Event mouse_event = InputManager::isAction(SDL_MOUSEMOTION);
	if (mouse_event.type != SDL_FIRSTEVENT && SDL_GetRelativeMouseMode())
	{
		calc_changed = true;
		//int x = mouse_event.motion.x; // position of mouse
		//int y = mouse_event.motion.y;
		player.rotate_x((float)mouse_event.motion.xrel);
		player.rotate_y((float)mouse_event.motion.yrel);
	}
}
 


void render(const double& delta)
{
	SDL_SetRenderDrawColor(renderer, BACKGROUND_COLOR.r, BACKGROUND_COLOR.g, BACKGROUND_COLOR.g, BACKGROUND_COLOR.a);
	SDL_RenderClear(renderer);


	// TODO: add floor texture
	for (int screen_y = 0; screen_y < WINDOW_HEIGHT; screen_y++)
	{
		

	}


	for (int screen_x = 0; screen_x < WINDOW_WIDTH; screen_x++)
	{
		Stripe stripe{screen_x, player};

		stripe.initSideDist();
		stripe.calculateDDA();
		stripe.calculateHeight();
		stripe.calculateColor();
		stripe.render(renderer);

	}

	

	
	
	
	deltas.push_back(delta);
	if (deltas.size() > 500) deltas.erase(deltas.begin());

	double delta_average = 0;

	for (double i : deltas)
	{
		delta_average += i;
	}

	delta_average /= deltas.size();

	Utils::render_text(std::to_string(1 / delta_average), { 255, 255, 255, 255 }, renderer, 10, 10, 40);

	Utils::render_text(std::to_string(deltas.size()), { 255, 255, 255, 255 }, renderer, 10, 100, 40);
	
	

	SDL_RenderPresent(renderer);
}

void deinitializeWindow()
{


	for (Block block : block_ids)
	{
		SDL_DestroyTexture(block.texture);
		block.texture = nullptr;
	}

	SDL_DestroyTexture(floor_texture);

	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);

	TTF_Quit();
	IMG_Quit();
	SDL_Quit();
}

