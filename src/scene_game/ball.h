#pragma once

#include <vector>

#include <raymath.h>

#include "../core/define.h"
#include "crusher.h"

class Ball {
public:
	enum class State {
		Alive,
		Crushed,
		Escaped,       // got passed the crusher
		Fully_Escaped, // completely out of view
	};

	Ball(f32 terminal);
	State tick(f32 dt, const Crusher &crusher);
	void draw(Vector2 offset) const;

private:
	friend class Ball_Manager;

	Vector2 m_center;
	f32 m_vel = 0.0f;
	f32 m_terminal = 0.0f;
};

class Ball_Manager {
public:
	Ball_Manager(const Crusher &crusher) : m_crusher(crusher) {}

	bool empty() const {return m_balls.empty();}
	void game_over();

	bool tick(f32 dt);  // return true if a ball has escaped
	void draw(Vector2 offset) const;

private:
	std::vector<Ball> m_balls;
	const Crusher &m_crusher;
	f32 m_spawn_timer = 0.0f;
	bool m_spawning = true;

	f32 m_elapsed_time = 0.0f;

private:
	void remove_ball(std::size_t index);
};
