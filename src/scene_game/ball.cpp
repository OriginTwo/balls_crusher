#include "../core/core.h"
#include "../global.h"
#include "crusher.h"
#include "ball.h"

#include <raymath.h>

namespace {
	constexpr f32 RADIUS = 30.0f;
	constexpr f32 X_RANGE = 1.0f/4.5f;
	constexpr f32 STRETCH_AMOUNT = 0.2f;
	constexpr f32 BOUNCE_ANIM_DECAY = 4.0f;
}

Ball::Ball(f32 terminal) : m_terminal(terminal) {
	m_center.x = (0.5f + Random::rand_float(-X_RANGE, X_RANGE))*Global.world_w;
	m_center.y = -RADIUS*2.0f;

	f32 hue = Random::rand_float()*360.0f;
	f32 sat = Random::rand_float(0.2f, 0.8f);
	f32 val = Random::rand_float(0.4f, 0.8f);
	m_color = ColorFromHSV(hue, sat, val);
}

Ball::State Ball::tick(f32 dt, f32 gravity, f32 bounce, const Crusher &crusher) {
	m_vel += gravity*dt;
	if (m_vel > m_terminal) m_vel = m_terminal;

	m_center.y += m_vel*dt;

	if (m_bounce_anim_strength > 0.0f) {
		m_bounce_anim_strength -= dt*BOUNCE_ANIM_DECAY;
		if (m_bounce_anim_strength < 0.0f) {
			m_bounce_anim_strength = 0.0f;
		}
	}

	Rectangle crush_left, crush_right;
	crusher.get_rects(crush_left, crush_right);

	State result = State::Alive;

	if (m_center.y - RADIUS > Global.world_h) {
		result = State::Fully_Escaped;
	} else if (m_center.y > crush_left.y + crush_left.height) {
		result = State::Escaped;
	} else if (m_center.y + RADIUS > crush_left.y) {
		Rectangle ball_rect = {
			m_center.x - RADIUS,
			m_center.y - RADIUS,
			RADIUS*2.0f,
			RADIUS*2.0f,
		};

		bool collide_left = CheckCollisionRecs(crush_left, ball_rect);
		bool collide_right = CheckCollisionRecs(crush_right, ball_rect);

		if (collide_left || collide_right) {
			if (crush_left.y <= m_center.y && m_center.y <= crush_left.y + crush_left.height) {
				if (collide_left && collide_right) {
					result = State::Crushed;
				} else {
					// pushed by crusher
					if (collide_left) {
						m_center.x = crush_left.x + crush_left.width;
					}
					if (collide_right) {
						m_center.x = crush_right.x;
					}
					m_vel = 0.0f;
				}
			} else {
				// bounce
				f32 dir = (m_center.y - crush_left.y) < 0.0f ? -1.0f : 1.0f;
				m_vel = bounce*dir;
				m_bounce_anim_strength = 1.0f;
			}
		}
	}

	return result;
}

void Ball::draw(Vector2 offset) const {
	f32 stretch = std::abs(m_vel)/m_terminal*STRETCH_AMOUNT;
	stretch -= STRETCH_AMOUNT*2.0f*m_bounce_anim_strength;
	f32 h_radius = RADIUS*(1.0f - stretch);
	f32 v_radius = RADIUS*(1.0f + stretch);
	DrawEllipseV(m_center + offset, h_radius, v_radius, m_color);
}


///////////////////////////////////////////////////////////
// MANAGER
///////////////////////////////////////////////////////////
namespace {
	constexpr f32 MIN_SPAWN_RATE = 1.8f;
	constexpr f32 MAX_SPAWN_RATE = 0.55f;
	constexpr f32 MIN_GRAVITY = 420.0f;
	constexpr f32 MAX_GRAVITY = 840.0f;
	constexpr f32 MIN_TERMINAL = 450.0f;
	constexpr f32 MAX_TERMINAL = 950.0f;
	constexpr f32 MIN_BOUNCE = 500.0f;
	constexpr f32 MAX_BOUNCE = 800.0f;
	constexpr f32 TERMINAL_RANGE = 16.0f;
	constexpr f32 TIME_UNTIL_MAX_DIFFICULTY = 300.0f;
}

Ball_Manager::Ball_Manager(Crusher *crusher) : m_crusher(crusher) {
	Particle::Emitter::Desc desc;
	desc.gravity = 1200.0f;
	desc.min_life_time = 1.0f;
	desc.max_life_time = 1.6f;
	desc.min_speed = 300.0f;
	desc.max_speed = 500.0f;
	desc.min_size = 8.0f;
	desc.max_size = 16.0f;
	desc.hue_range = 24.0f;
	desc.sat_range = 0.1f;
	m_particle.set_desc(desc);
}

void Ball_Manager::game_over() {
	m_spawning = false;
	for (Ball &ball : m_balls) {
		ball.m_terminal = MAX_TERMINAL;
	}
}

bool Ball_Manager::tick(f32 dt) {
	m_elapsed_time += dt;

	m_particle.tick(dt);

	f32 t = Clamp(m_elapsed_time/TIME_UNTIL_MAX_DIFFICULTY, 0.0f, 1.0f);
	f32 curve_dec = (1.0f - t)*(1.0f - t);
	f32 curve_inc = t*t;

	m_spawn_timer -= dt;
	if (m_spawning && m_spawn_timer <= 0.0f) {
		f32 terminal = MIN_TERMINAL + (MAX_TERMINAL - MIN_TERMINAL)*curve_inc;
		terminal += Random::rand_float(-TERMINAL_RANGE, TERMINAL_RANGE);
		m_balls.push_back(Ball(terminal));

		f32 spawn_rate = MAX_SPAWN_RATE + (MIN_SPAWN_RATE - MAX_SPAWN_RATE)*curve_dec;
		spawn_rate = Random::rand_float(spawn_rate*0.8f, spawn_rate*1.2f);
		m_spawn_timer = spawn_rate;
	}


	bool any_escaped = false;

	f32 gravity = MIN_GRAVITY + (MAX_GRAVITY - MIN_GRAVITY)*curve_inc;
	f32 bounce = MIN_BOUNCE + (MAX_BOUNCE - MIN_BOUNCE)*curve_inc;

	for (size_t i = 0; i < m_balls.size(); i++) {
		Ball::State state = m_balls[i].tick(dt, gravity, bounce, *m_crusher);
		switch (state) {
		case Ball::State::Alive: break;

		case Ball::State::Crushed: {
			i32 index = Random::rand_int(0, 4);
			Audio::play_sound(Sound_ID(i32(Sound_ID::Ball_Crushed_1) + index));

			m_particle.emit(m_balls[i].m_center, 24, m_balls[i].m_color);
			m_crusher->draw_splat(m_balls[i].m_color);

			remove_ball(i);
			i--;

			Global.score++;
		} break;

		case Ball::State::Escaped: any_escaped = true; break;

		case Ball::State::Fully_Escaped: {
			any_escaped = true;
			remove_ball(i);
			i--;
		} break;
		}
	}

	return any_escaped;
}

void Ball_Manager::draw(Vector2 offset) const {
	for (const Ball &ball : m_balls) {
		ball.draw(offset);
	}
}

void Ball_Manager::remove_ball(std::size_t index) {
	// unordered remove
	m_balls[index] = m_balls.back();
	m_balls.pop_back();
}
