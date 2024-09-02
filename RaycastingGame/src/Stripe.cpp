#include "Stripe.h"

#include <vector>
#include <algorithm>

#include "Utils.h"
#include "Global.h"

Stripe::Stripe(const int& screen_x, const Player& player)
	:m_screen_x(screen_x), m_player(player)
{

	const float inv_window_width = 1.0f / WINDOW_WIDTH; // to avoid division later on
	// Calculate the ray position and direction
	m_camera_x = -1 * (2 * screen_x * inv_window_width - 1); // x-coordinate in camera space
	m_ray_dir_x = player.direction_x + player.plane_x * m_camera_x; // ray direction
	m_ray_dir_y = player.direction_y + player.plane_y * m_camera_x;
	//Utils::normalize(m_ray_dir_x, m_ray_dir_y);// add for fisheye effect

	m_true_ray_dir_x = m_ray_dir_x;
	m_true_ray_dir_y = m_ray_dir_y;

	Utils::normalize(m_true_ray_dir_x, m_true_ray_dir_y);

	// Which box of the map the player is in
	m_map_x = int(player.pos_x);
	m_map_y = int(player.pos_y);

	// Length of ray from one x or y-side to next x or y-side
	m_delta_dist_x = (m_ray_dir_x == 0) ? 1e30f : fabs(1 / m_ray_dir_x);
	m_delta_dist_y = (m_ray_dir_y == 0) ? 1e30f : fabs(1 / m_ray_dir_y);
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

			m_true_wall_dist = (m_map_x - m_player.pos_x + (1 - m_step_x) / 2) / (float)m_true_ray_dir_x;
		}
		else
		{
			m_side_dist_y += m_delta_dist_y;
			m_map_y += m_step_y;
			if (m_north) m_side = NORTH;
			else m_side = SOUTH;

			m_true_wall_dist = (m_map_y - m_player.pos_y + (1 - m_step_y) / 2) / (float)m_true_ray_dir_y;
		}

		// Check if ray has hit a wall
		int map_size_x = static_cast<int>(game_map.size()) - 1;

		if (m_true_wall_dist >= m_player.render_distance) {
			m_too_far = true;
			m_hit = true;
		}

		else if (game_map[std::clamp(m_map_x, 0, map_size_x)][std::clamp(m_map_y, 0, static_cast<int>(game_map[std::clamp(m_map_x, 0, map_size_x)].size()))] > 0) m_hit = true;
	}
	
}

void Stripe::calculateHeight()
{
	//if (m_too_far) return;

	if (m_side == NORTH || m_side == SOUTH) m_perp_wall_dist = (m_map_y - m_player.pos_y + (1 - m_step_y) / 2) / (float)m_ray_dir_y;
	else									m_perp_wall_dist = (m_map_x - m_player.pos_x + (1 - m_step_x) / 2) / (float)m_ray_dir_x;

	m_line_height = static_cast<int>(WINDOW_HEIGHT / (m_perp_wall_dist * m_player.plane_length)); // adjusted for fov

	m_draw_start = std::clamp(static_cast<int>((-m_line_height * 0.5f + WINDOW_HEIGHT * 0.5f) - m_player.pitch), -m_line_height, WINDOW_HEIGHT);
	m_draw_end = std::clamp(static_cast<int>((m_line_height * 0.5f + WINDOW_HEIGHT * 0.5f) - m_player.pitch), -1, WINDOW_HEIGHT);
}

void Stripe::calculateColor()
{
	if (m_too_far) return;

	const int map_y_clamped = std::clamp(m_map_y, 0, static_cast<int>(game_map[std::clamp(m_map_x, 0, static_cast<int>(game_map.size()))].size()));
	block = block_ids[std::clamp(game_map[std::clamp(m_map_x, 0, static_cast<int>(game_map.size()))][map_y_clamped], 0, static_cast<int>(block_ids.size()))];

	switch (m_side)
	{
	case NORTH:
		m_color = block.north_color;
		wall_x = m_player.pos_x + m_perp_wall_dist * static_cast<float>(m_ray_dir_x);
		break;
	case EAST:
		m_color = block.east_color;
		wall_x = m_player.pos_y + m_perp_wall_dist * static_cast<float>(m_ray_dir_y);
		break;
	case SOUTH:
		m_color = block.south_color;
		wall_x = m_player.pos_x + m_perp_wall_dist * static_cast<float>(m_ray_dir_x);
		break;
	case WEST:
		m_color = block.west_color;
		wall_x = m_player.pos_y + m_perp_wall_dist * static_cast<float>(m_ray_dir_y);
		break;
	default:
		m_color = { 255, 255, 255, 255 };
		break;
	}

	m_shading_factor = std::max(0.0f, 1.0f - (m_true_wall_dist / m_player.render_distance));

	m_color.r = static_cast<Uint8>(m_color.r * m_shading_factor);
	m_color.g = static_cast<Uint8>(m_color.g * m_shading_factor);
	m_color.b = static_cast<Uint8>(m_color.b * m_shading_factor);

	m_floor_color.r = static_cast<Uint8>(m_floor_color.r * m_shading_factor);
	m_floor_color.g = static_cast<Uint8>(m_floor_color.g * m_shading_factor);
	m_floor_color.b = static_cast<Uint8>(m_floor_color.b * m_shading_factor);

}


void Stripe::render(SDL_Renderer* renderer)
{



	if (m_too_far && BACKGROUND_COLOR.r == m_floor_color.r && BACKGROUND_COLOR.g == m_floor_color.g && BACKGROUND_COLOR.b == m_floor_color.b)return;

	SDL_SetRenderDrawColor(renderer, m_floor_color.r, m_floor_color.g, m_floor_color.b, m_floor_color.a); // necesarry for adding a floor of one color but thats not what we want
	SDL_RenderDrawLine(renderer, m_screen_x, m_draw_end - 1, m_screen_x, WINDOW_HEIGHT);

	if (!block.transparent) 
	{
		SDL_SetRenderDrawColor(renderer, m_color.r, m_color.g, m_color.b, m_color.a);
		SDL_RenderDrawLine(renderer, m_screen_x, m_draw_start, m_screen_x, m_draw_end);
	}
	
	if (block.texture != nullptr)
	{
		wall_x -= floorf(wall_x);
		tex_x = static_cast<int>(wall_x * block.texture_width);

		if (((m_side == EAST || m_side == WEST) && m_ray_dir_x > 0) ||
			((m_side == NORTH || m_side == SOUTH) && m_ray_dir_y < 0)) tex_x = block.texture_width - tex_x - 1;

		SDL_Rect sourceRect = { tex_x, 0, 1, block.texture_height};
		SDL_Rect destRect = { m_screen_x, m_draw_start, 1, m_line_height };

		SDL_SetTextureColorMod(block.texture, static_cast<Uint8>(255 * m_shading_factor), static_cast<Uint8>(255 * m_shading_factor), static_cast<Uint8>(255 * m_shading_factor));

		SDL_RenderCopy(renderer, block.texture, &sourceRect, &destRect);
	}
}
