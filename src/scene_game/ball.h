#pragma once

#include "../core/define.h"
#include "particle.h"
#include "crusher.h"

#include <raylib.h>

#include <vector>

class Ball {
public:
	enum class State {
		Alive,
		Crushed,
		Escaped,       // got passed the crusher
		Fully_Escaped, // completely out of view
	};

	Ball(f32 terminal);
	State tick(f32 dt, f32 gravity, f32 bounce, const Crusher &crusher);
	void draw(Vector2 offset) const;

private:
	friend class Ball_Manager;

	Vector2 m_center;
	f32 m_vel = 0.0f;
	f32 m_terminal = 0.0f;
	Color m_color = MAROON;

	f32 m_bounce_anim_strength = 0.0f;
};

class Ball_Manager {
public:
	Ball_Manager(Crusher *crusher);

	bool empty() const {return m_balls.empty();}
	void game_over();

	bool tick(f32 dt);  // return true if a ball has escaped
	void draw(Vector2 offset) const;
	void draw_particle(Vector2 offset) const {
		m_particle.draw(offset);
	}

private:
	std::vector<Ball> m_balls;
	Crusher *m_crusher;
	f32 m_spawn_timer = 0.0f;
	bool m_spawning = true;

	f32 m_elapsed_time = 0.0f;

	Particle::Circle_Emitter m_particle;

private:
	void remove_ball(std::size_t index);
};
