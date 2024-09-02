#pragma once

#include <vector>
#include <string>

#include <SDL.h>

#include "Player.h"

namespace Utils
{
	double degToRad(const double& deg);
	double radToDeg(const double& rad);

	SDL_Texture* loadTexture(const std::string& filePath, SDL_Renderer* renderer);

	void normalize(double& x_value, double& y_value);

	std::vector<std::vector<int>> loadMap(const std::string& path, Player& player);

	void render_text(const std::string& text, const SDL_Color& text_color, SDL_Renderer* renderer, const int& pos_x, const int& pos_y, const int& size);
}
