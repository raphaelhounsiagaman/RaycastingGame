#include "Utils.h"

#include <vector>
#include <string>

#include <SDL.h>
#include <SDL_image.h>
#include <SDL_ttf.h>

#include "Player.h"
#include "Global.h"

namespace Utils
{

	double degToRad(const double& deg)
	{
		return deg * M_PI / 180.0;
	}

	double radToDeg(const double& rad)
	{
		return rad * 180.0 / M_PI;
	}

	double lerp(const double& p_from, const double& p_to, const double& p_weight)
	{ 
		return p_from + (p_to - p_from) * p_weight; 
	}

	double inverse_lerp(const double& p_from, const double& p_to, const double& p_value) 
	{
		return (p_value - p_from) / (p_to - p_from);
	}

	double remap(const double&  p_value, const double&  p_istart, const double& p_istop, const double& p_ostart, const double& p_ostop) 
	{
		return lerp(p_ostart, p_ostop, inverse_lerp(p_istart, p_istop, p_value));
	}

	SDL_Texture* loadTexture(const std::string& filePath, SDL_Renderer* renderer)
	{
		// Load image as SDL_Surface
		SDL_Surface* tempSurface = IMG_Load(filePath.c_str());
		if (!tempSurface) {
			// Handle error, for example:
			printf("Unable to load image %s! SDL_image Error: %s\n", filePath.c_str(), IMG_GetError());
			return nullptr;
		}

		// Convert SDL_Surface to SDL_Texture
		SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, tempSurface);
		if (!texture) {
			// Handle error, for example:
			printf("Unable to create texture from %s! SDL Error: %s\n", filePath.c_str(), SDL_GetError());
		}

		// Clean up the surface, as we now have the texture
		SDL_FreeSurface(tempSurface);

		return texture;
	}

	void normalize(double& x_value, double& y_value)
	{
		double length = sqrt(pow(x_value, 2) + pow(y_value, 2));

		x_value = x_value / length;
		y_value = y_value / length;
	}

	std::vector<std::vector<int>> loadMap(const std::string& path, Player& player)
	{
		std::vector<std::vector<int>> loading_map = {};

		SDL_Surface* tempSurface = IMG_Load(path.c_str());
		if (!tempSurface) {

			printf("Unable to load image %s! SDL_image Error: %s\n", path.c_str(), IMG_GetError());
			return loading_map;
		}

		int map_width = tempSurface->w;
		int map_height = tempSurface->h;

		loading_map.reserve(map_height);

		for (int x = 0; x < map_height; x++)
		{
			loading_map.push_back({});

			for (int y = 0; y < map_width; y++)
			{
				loading_map[x].push_back(0);

			}
		}

		SDL_LockSurface(tempSurface);

		Uint32* pixels = (Uint32*)tempSurface->pixels;

		SDL_Color color;

		int bad_pixels = 0;

		for (int x = 0; x < map_height; x++)
		{
			for (int y = 0; y < map_width; y++)
			{
				Uint32 pixel = pixels[(x * tempSurface->w) + y];

				SDL_GetRGBA(pixel, tempSurface->format, &color.r, &color.g, &color.b, &color.a);

				if (color.r == 255 && color.g == 255 && color.b == 255 && color.a == 255) loading_map[x][y] = 0;
				else if (color.r == 0 && color.g == 0 && color.b == 0 && color.a == 255)  loading_map[x][y] = 1;



				else if (color.r == 0 && color.g == 255 && color.b == 0 && color.a == 255)
				{
					loading_map[x][y] = 0;
					player.pos_x = x + 0.5f;
					player.pos_y = y + 0.5f;
				}


				else 
				{ 
					loading_map[x][y] = 0;
					bad_pixels++;
				}
			}
		}

		if (bad_pixels != 0) LOG("Map Texture doesn't seem like it should be used as a map texture. " << bad_pixels << " pixels have unadressed values");

		SDL_UnlockSurface(tempSurface);
		SDL_FreeSurface(tempSurface);

		return loading_map;
	}

	void render_text(const std::string& text, const SDL_Color& text_color, SDL_Renderer* renderer, const int& pos_x, const int& pos_y, const int& size) {

		// Load the font
		TTF_Font* font = TTF_OpenFont((resource_path + font_path).c_str(), size);
		if (!font) {
			printf("Unable to load image %s! SDL_image Error: %s\n", (resource_path + font_path).c_str(), TTF_GetError());
		}

		// Create a surface containing the text
		SDL_Surface* textSurface = TTF_RenderText_Solid(font, text.c_str(), text_color);
		if (!textSurface) {
			printf("Unable to create Surface from Font %s! SDL_image Error: %s\n", (resource_path + font_path).c_str(), TTF_GetError());
		}
		TTF_CloseFont(font);

		// Convert surface to texture
		SDL_Texture* textTexture = SDL_CreateTextureFromSurface(renderer, textSurface);
		if (!textTexture) {
			printf("Unable to create Texture from Surface %s! SDL_image Error: %s\n", (resource_path + font_path).c_str(), SDL_GetError());
		}
		SDL_FreeSurface(textSurface);


		SDL_Rect destination_rect = { pos_x,pos_y,(int)text.size() * size,size };

		// Render texture to screen
		SDL_RenderCopy(renderer, textTexture, NULL, &destination_rect);
		SDL_DestroyTexture(textTexture);
	}


}

