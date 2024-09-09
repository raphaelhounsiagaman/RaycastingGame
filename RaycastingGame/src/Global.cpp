#include "Global.h"

#include <string>
#include <vector>

#include <SDL.h>

#include "Block.h"

extern std::vector<std::vector<int>> game_map = {
	{1,1,1},
	{1,0,1},
	{1,1,1}
};

extern std::vector<Block> block_ids = {};

extern const int WINDOW_WIDTH = 1920;
extern const int WINDOW_HEIGHT = 1080;

extern const std::string resource_path = "Resources/";
extern const std::string font_path = "font.ttf";
extern std::string map_path = "Maps/Map6.png";
extern std::string floor_path = "Floor.png";

extern const SDL_Color BACKGROUND_COLOR = { 50, 50, 50, 255 };

extern SDL_Texture* floor_texture = nullptr;


