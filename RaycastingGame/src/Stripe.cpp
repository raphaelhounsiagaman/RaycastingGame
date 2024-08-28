#include "Stripe.h"

#include <vector>
#include <algorithm>

#include "Global.h"

extern const int WINDOW_WIDTH;
extern const int WINDOW_HEIGHT;

Stripe::Stripe(const int& screen_x, const Player& player,SDL_Renderer* renderer)
	:m_screen_x(screen_x), m_player(player), m_renderer(renderer)
{

	// Calculate the ray position and direction
	m_camera_x = -1 * (2 * screen_x / (float)WINDOW_WIDTH - 1); // x-coordinate in camera space
	m_ray_dir_x = player.direction_x + player.plane_x * m_camera_x; // ray direction
	m_ray_dir_y = player.direction_y + player.plane_y * m_camera_x;

	m_true_ray_dir_x = m_ray_dir_x;
	m_true_ray_dir_y = m_ray_dir_y;

	normalize(m_true_ray_dir_x, m_true_ray_dir_y);
	//normalize(m_ray_dir_x, m_ray_dir_y);// add for fisheye effect

	// Which box of the map the player is in
	m_map_x = int(player.pos_x);
	m_map_y = int(player.pos_y);

	// Length of ray from current position to next x or y-side
	m_side_dist_x = 0;
	m_side_dist_y = 0;

	// Length of ray from one x or y-side to next x or y-side
	m_delta_dist_x = (m_ray_dir_x == 0) ? 1e30 : fabs(1 / m_ray_dir_x);
	m_delta_dist_y = (m_ray_dir_y == 0) ? 1e30 : fabs(1 / m_ray_dir_y);
	m_perp_wall_dist = 0;
	m_true_wall_dist = 0;

	// Direction to step in x and y
	m_step_x = 0;
	m_step_y = 0;

	m_hit = false; 
	m_too_far = false;
	m_side = NORTH;

	m_north = false;
	m_east = false;

	m_line_height = 0;
	m_draw_start = 0;
	m_draw_end = 0;

	m_color = {};
}

void Stripe::initSideDist()
{
	// Calculate step and initial sideDist
	if (m_ray_dir_x < 0.f)
	{
		m_step_x = -1;
		m_side_dist_x = (m_player.pos_x - m_map_x) * m_delta_dist_x;
	}
	else
	{
		m_east = true;
		m_step_x = 1;
		m_side_dist_x = (m_map_x + 1.f - m_player.pos_x) * m_delta_dist_x;
	}
	if (m_ray_dir_y < 0.f)
	{
		
		m_step_y = -1;
		m_side_dist_y = (m_player.pos_y - m_map_y) * m_delta_dist_y;
	}
	else
	{
		m_north = true;
		m_step_y = 1;
		m_side_dist_y = (m_map_y + 1.f - m_player.pos_y) * m_delta_dist_y;
	}
}

void Stripe::calculateDDA()
{
	while (!m_hit)
	{
		// Jump to next map square, OR in x-direction, OR in y-direction
		if (m_side_dist_x < m_side_dist_y)
		{
			m_side_dist_x += m_delta_dist_x;
			m_map_x += m_step_x;
			if (m_east) m_side = EAST;
			else m_side = WEST;

			m_perp_wall_dist = (m_map_x - m_player.pos_x + (1 - m_step_x) / 2) / (float)m_ray_dir_x;
			m_true_wall_dist = (m_map_x - m_player.pos_x + (1 - m_step_x) / 2) / (float)m_true_ray_dir_x;
		}
		else
		{
			m_side_dist_y += m_delta_dist_y;
			m_map_y += m_step_y;
			if (m_north) m_side = NORTH;
			else m_side = SOUTH;

			m_perp_wall_dist = (m_map_y - m_player.pos_y + (1 - m_step_y) / 2) / (float)m_ray_dir_y;
			m_true_wall_dist = (m_map_y - m_player.pos_y + (1 - m_step_y) / 2) / (float)m_true_ray_dir_y;
		}

		m_too_far = m_true_wall_dist >= m_player.render_distance;
		m_hit = m_too_far;
		
		// Check if ray has hit a wall
		int map_size_x = static_cast<int>(game_map.size());
		
		if (game_map[std::clamp(m_map_x, 0, map_size_x)][std::clamp(m_map_y, 0, static_cast<int>(game_map[std::clamp(m_map_x, 0, map_size_x)].size()))] > 0) m_hit = true;
	}
}

void Stripe::calculateHeight()
{
	m_line_height = (int)(WINDOW_HEIGHT / m_perp_wall_dist / m_player.plane_length); // adjusted for fov

	if(m_too_far) m_line_height = (int)(WINDOW_HEIGHT / m_perp_wall_dist / m_player.plane_length);

	m_draw_start = (int)((-m_line_height / 2 + WINDOW_HEIGHT / 2) - m_player.pitch);

	m_draw_end = (int)((m_line_height / 2 + WINDOW_HEIGHT / 2) - m_player.pitch);
}

void Stripe::calculateColor()
{

	if (m_too_far)
	{
		m_color = { 0, 0, 0, 255 };
		return;
	}

	block = block_ids[std::clamp(game_map[std::clamp(m_map_x, 0, static_cast<int>(game_map.size()))][std::clamp(m_map_y, 0, static_cast<int>(game_map[std::clamp(m_map_x, 0, static_cast<int>(game_map.size()))].size()))], 0, static_cast<int>(block_ids.size()))];

	switch (m_side)
	{
	case NORTH:
		m_color = block.north_color;
		block.wall_x = m_player.pos_x + m_perp_wall_dist * (float)m_ray_dir_x;
		break;
	case EAST:
		m_color = block.east_color;
		block.wall_x = m_player.pos_y + m_perp_wall_dist * (float)m_ray_dir_y;
		break;
	case SOUTH:
		m_color = block.south_color;
		block.wall_x = m_player.pos_x + m_perp_wall_dist * (float)m_ray_dir_x;
		break;
	case WEST:
		m_color = block.west_color;
		block.wall_x = m_player.pos_y + m_perp_wall_dist * (float)m_ray_dir_y;
		break;
	default:
		m_color = { 255, 255, 255, 255 };
		break;
	}
	
	// TODO: move this somewhere else!

	m_color = { m_color.r * (1 - m_true_wall_dist / m_player.render_distance), m_color.g * (1 - m_true_wall_dist / m_player.render_distance), m_color.b * (1 - m_true_wall_dist / m_player.render_distance), m_color.a };
}

void Stripe::render() 
{
	// Draw the vertical line

	

	if (m_too_far)
	{

		SDL_SetRenderDrawColor(m_renderer, m_floor_color.r, m_floor_color.g, m_floor_color.b, m_floor_color.a); // necesarry for adding a floor of one color but thats not what we want
		SDL_RenderDrawLine(m_renderer, m_screen_x, m_draw_end, m_screen_x, WINDOW_HEIGHT);


		//SDL_SetRenderDrawColor(m_renderer, m_floor_color.r, m_floor_color.g, m_floor_color.b, m_floor_color.a); // necesarry for adding a floor of one color but thats not what we want
		//SDL_RenderDrawLine(m_renderer, m_screen_x, int((WINDOW_HEIGHT + WINDOW_HEIGHT / m_player.render_distance / m_player.plane_length) / 2 - m_player.pitch), m_screen_x, WINDOW_HEIGHT);

		SDL_SetRenderDrawColor(m_renderer, m_color.r, m_color.g, m_color.b, m_color.a);
		SDL_RenderDrawLine(m_renderer, m_screen_x, m_draw_start, m_screen_x, m_draw_end);

		//SDL_SetRenderDrawColor(m_renderer, m_color.r, m_color.g, m_color.b, m_color.a);
		//SDL_RenderDrawLine(m_renderer, m_screen_x, int((WINDOW_HEIGHT - WINDOW_HEIGHT / m_player.render_distance / m_player.plane_length) / 2 - m_player.pitch) + 1, m_screen_x, int((WINDOW_HEIGHT + WINDOW_HEIGHT / m_player.render_distance / m_player.plane_length) / 2 - m_player.pitch));
		return;
	}
	
	SDL_SetRenderDrawColor(m_renderer, m_floor_color.r, m_floor_color.g, m_floor_color.b, m_floor_color.a); // necesarry for adding a floor of one color but thats not what we want
	SDL_RenderDrawLine(m_renderer, m_screen_x, m_draw_end, m_screen_x, WINDOW_HEIGHT);

	if (!block.transparent) 
	{
		SDL_SetRenderDrawColor(m_renderer, m_color.r, m_color.g, m_color.b, m_color.a);
		SDL_RenderDrawLine(m_renderer, m_screen_x, m_draw_start, m_screen_x, m_draw_end);
	}
	
	if (block.texture != nullptr)
	{
		block.wall_x -= floor(block.wall_x);
		block.tex_x = int(block.wall_x * block.texture_width);
		if ((m_side == EAST || m_side == WEST) && m_ray_dir_x > 0) block.tex_x = block.texture_width - block.tex_x - 1;
		if ((m_side == NORTH || m_side == SOUTH) && m_ray_dir_y < 0) block.tex_x = block.texture_width - block.tex_x - 1;
		
		SDL_Rect sourceRect = { block.tex_x, 0, 1, block.texture_height};
		SDL_Rect destRect = { m_screen_x, m_draw_start, 1, m_line_height };

		SDL_RenderCopy(m_renderer, block.texture, &sourceRect, &destRect);
	}
}
