#pragma once

#include <iostream>

#ifndef LOG
#define LOG(x) std::cout<< "Logging: " << x << "\n";
#endif

#include <vector>

#include "Block.h"



extern std::vector<std::vector<int>> game_map;

extern const int WINDOW_WIDTH;
extern const int WINDOW_HEIGHT;

extern const std::string resource_path;
extern const std::string font_path;
extern std::string floor_path;
extern std::string map_path;

const enum WallSide
{
	NORTH = 0,
	EAST = 1,
	SOUTH = 2,
	WEST = 3,
};

extern std::vector<Block> block_ids;

extern const SDL_Color BACKGROUND_COLOR;

extern SDL_Texture* floor_texture;
