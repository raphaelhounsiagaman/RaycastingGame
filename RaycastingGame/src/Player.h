#pragma once
#include <vector>

//#include "Global.h"

class Player
{
private:
	Player() = delete;
public:
	Player(const float& x, const float& y);

	void rotate_x(const float& amount);
	void rotate_y(const float& amount);

	void move(const float& angle_offset, const double& delta);

public:

	float pos_x = 1.5f;
	float pos_y = 1.5f;

	double direction_x = 0.f;
	double direction_y = 1.f;

	double plane_length = 1;

	double plane_x = -1.f;
	double plane_y = 0.f;

	float pitch = 0;
	
	float render_distance = 10.f;

	float move_speed = 0;

private:

	bool canMove(const double& next_x, const double& next_y);

private:
	
	float m_dir_angle = 90.f;
	float m_dir_v_angle = 0.f; // vertical angle
	float m_fov = 90;
	
	float m_move_speed = 3.0f;
	float m_size = 0.1f;

	float m_rotation_sens = 0.15f;
};

