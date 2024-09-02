#include "Block.h"

#include "Global.h"

Block::Block(const SDL_Color& n_north_color, const SDL_Color& n_east_color, const SDL_Color& n_south_color, const SDL_Color& n_west_color)
	:north_color(n_north_color), east_color(n_east_color), south_color(n_south_color), west_color(n_west_color)
{

}

Block::Block(const SDL_Color& n_north_color, const SDL_Color& n_east_color, const SDL_Color& n_south_color, const SDL_Color& n_west_color, SDL_Texture* n_texture)
	:north_color(n_north_color), east_color(n_east_color), south_color(n_south_color), west_color(n_west_color), texture(n_texture)
{
}

Block::Block(const SDL_Color& n_north_color, const SDL_Color& n_east_color, const SDL_Color& n_south_color, const SDL_Color& n_west_color, SDL_Texture* n_texture, const bool& n_transparent)
	:north_color(n_north_color), east_color(n_east_color), south_color(n_south_color), west_color(n_west_color), texture(n_texture), transparent(n_transparent)
{
}

