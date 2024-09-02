#include "Player.h"

#include <cmath>
#include <algorithm>

#include "Global.h"
#include "Utils.h"

Player::Player(const float& x, const float& y)
	: pos_x(x), pos_y(y){}

void Player::rotate_x(const float& amount)
{
	m_dir_angle -= amount * m_rotation_sens;

	m_dir_angle = (float)fmod(360 + fmod(m_dir_angle, 360), 360);

	// TODO: make fov actually be a fov in degrees
	direction_x = cos(Utils::degToRad(m_dir_angle));
	direction_y = sin(Utils::degToRad(m_dir_angle));

	const int plane_angle = 90;
	
	plane_x = (direction_x * cos(Utils::degToRad(plane_angle)) - direction_y * sin(Utils::degToRad(plane_angle))) * tan(Utils::degToRad(m_fov / 2));
	plane_y = (direction_x * sin(Utils::degToRad(plane_angle)) + direction_y * cos(Utils::degToRad(plane_angle))) * tan(Utils::degToRad(m_fov / 2));

	plane_length = sqrt(pow(plane_x, 2) + pow(plane_y, 2));
}

void Player::rotate_y(const float& amount)
{
	m_dir_v_angle += amount * m_rotation_sens;
	m_dir_v_angle = std::clamp(m_dir_v_angle, -89.f, 89.f);

	pitch = m_dir_v_angle * 20;
}

void Player::move(const float& angle_offset, const double& delta)
{
	double move_x = cos(Utils::degToRad(m_dir_angle + angle_offset)) * m_move_speed * delta;
	double move_y = sin(Utils::degToRad(m_dir_angle + angle_offset)) * m_move_speed * delta;

	if (canMove(pos_x + move_x, pos_y))
		pos_x += (float)move_x;
	if (canMove(pos_x, pos_y + move_y))
		pos_y += (float)move_y;
}

bool Player::canMove(const double& next_x, const double& next_y)
{
	int map_x = int(std::clamp(next_x, 0.0, static_cast<double>(game_map.size())));
	int map_y = int(std::clamp(next_y, 0.0, static_cast<double>(game_map[map_x].size())));
	return game_map[map_x][map_y] == 0;
}
