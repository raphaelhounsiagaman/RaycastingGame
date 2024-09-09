#pragma once
#include <vector>

#include "Global.h"
#include "Player.h"
#include "SDL.h"


class Stripe
{
private:
	Stripe() = delete;
public:
	Stripe(const int& screen_x, const Player& player);

	void initSideDist();
	void calculateDDA();
	void calculateHeight();
	void calculateColor();

	void render(SDL_Renderer* renderer);

private:

	const int& m_screen_x;
	const Player& m_player;

	float m_camera_x = 0;
	double m_ray_dir_x = 0;
	double m_ray_dir_y = 0;
	double m_true_ray_dir_x = 0;
	double m_true_ray_dir_y = 0;


	int m_map_x = 0;
	int m_map_y = 0;

	double m_side_dist_x = 0;
	double m_side_dist_y = 0;

	double m_delta_dist_x = 0;
	double m_delta_dist_y = 0;
	float m_perp_wall_dist = 0;
	float m_true_wall_dist = 0;

	int m_step_x = 0;
	int m_step_y = 0;

	bool m_hit = false;
	bool m_too_far = false;
	WallSide m_side = NORTH;

	bool m_north = false;
	bool m_east = false;

	int m_line_height = 0;
	int m_draw_start = 0;
	int m_draw_end = 0;

	SDL_Color m_color = {};
	SDL_Color m_floor_color = { 0, 0, 0, 255 };

	float m_shading_factor = 0;

	Block& block = block_ids[1];

	float wall_x = 0;           // X coordinate on the wall where the ray hits
	int tex_x = 0;
};



