#pragma once
#include "SDL.h"

struct Block
{
public:
	
	Block(const SDL_Color& n_north_color, const SDL_Color& n_east_color, const SDL_Color& n_south_color, const SDL_Color& n_west_color);
	Block(const SDL_Color& n_north_color, const SDL_Color& n_east_color, const SDL_Color& n_south_color, const SDL_Color& n_west_color, SDL_Texture* n_texture);
	Block(const SDL_Color& n_north_color, const SDL_Color& n_east_color, const SDL_Color& n_south_color, const SDL_Color& n_west_color, SDL_Texture* n_texture, const bool& n_transparent);

	SDL_Color north_color;
	SDL_Color east_color;
	SDL_Color south_color;
	SDL_Color west_color;

	SDL_Texture* texture = nullptr;

	int texture_width = 0;      // Width of the texture
	int texture_height = 0;     // Height of the texture
	float wall_x = 0;           // X coordinate on the wall where the ray hits
	int tex_x = 0;

	bool transparent = false;

};

