#pragma once

#include <vector>

#include <raymath.h>

#include "../core/define.h"
#include "crusher.h"

class Ball {
public:
	Ball();
	bool tick(f32 dt, const Crusher &crusher);  // return true if hasn't been crushed
	void draw() const;

private:
	Vector2 m_center;
	f32 m_vel = 0.0f;
};

class Ball_Manager {
public:
	Ball_Manager(const Crusher &crusher) : m_crusher(crusher) {}
	void tick(f32 dt);
	void draw();

private:
	std::vector<Ball> m_balls;
	const Crusher &m_crusher;
	f32 m_spawn_timer = 0.0f;
};
