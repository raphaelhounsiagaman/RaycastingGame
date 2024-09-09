#pragma once
#include "SDL.h"

struct Block
{
public:
	
	Block() = default;
	Block(SDL_Texture* n_texture);

	SDL_Texture* texture = nullptr;

	int texture_width = 0;      // Width of the texture
	int texture_height = 0;     // Height of the texture
	

};

