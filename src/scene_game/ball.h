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
		Escaped,
	};

	Ball();
	State tick(f32 dt, const Crusher &crusher);
	void draw() const;

private:
	Vector2 m_center;
	f32 m_vel = 0.0f;
};

class Ball_Manager {
public:
	Ball_Manager(const Crusher &crusher) : m_crusher(crusher) {}
	bool tick(f32 dt);  // return true if a ball has escaped
	void draw();

private:
	std::vector<Ball> m_balls;
	const Crusher &m_crusher;
	f32 m_spawn_timer = 0.0f;
};
