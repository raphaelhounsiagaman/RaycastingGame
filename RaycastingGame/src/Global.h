#pragma once

#include <iostream>
#include <vector>

#include "Block.h"

#ifndef LOG
#define LOG(x) std::cout<< "Logging: " << x << "\n";
#endif

double degToRad(const double& deg);
double radToDeg(const double& rad);

SDL_Texture* loadTexture(const std::string& filePath, SDL_Renderer* renderer);

void normalize(double& x_value, double& y_value);

extern std::vector<std::vector<int>> game_map;

extern const int WINDOW_WIDTH;
extern const int WINDOW_HEIGHT;

const enum WallSide
{
	NORTH = 0,
	EAST = 1,
	SOUTH = 2,
	WEST = 3,
};

extern std::vector<Block> block_ids;

extern SDL_Texture* floor_texture;

extern std::string resource_path;