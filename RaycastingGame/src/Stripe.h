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
	Stripe(const int& screen_x, const Player& player, SDL_Renderer* renderer);

	void initSideDist();
	void calculateDDA();
	void calculateHeight();
	void calculateColor();
	void render();

private:

	const int& m_screen_x;
	const Player& m_player;
	SDL_Renderer* m_renderer;

	float m_camera_x;
	double m_ray_dir_x;
	double m_ray_dir_y;

	double m_true_ray_dir_x;
	double m_true_ray_dir_y;

	int m_map_x;
	int m_map_y;

	double m_side_dist_x;
	double m_side_dist_y;

	double m_delta_dist_x;
	double m_delta_dist_y;
	float m_perp_wall_dist;
	float m_true_wall_dist;

	int m_step_x;
	int m_step_y;

	bool m_hit;
	bool m_too_far;
	WallSide m_side;

	bool m_north;
	bool m_east;

	int m_line_height;
	int m_draw_start;
	int m_draw_end;

	SDL_Color m_color;
	const SDL_Color m_floor_color{ 100, 100, 100, 255 };

	Block block = block_ids[1];

};

