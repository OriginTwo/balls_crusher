#include <raylib.h>
#include <raymath.h>

#include "../core/core.h"
#include "../global.h"
#include "crusher.h"
#include "ball.h"

namespace {
	// factor of window width
	constexpr f32 RADIUS = 30.0f;
	constexpr f32 GRAVITY = 2.5f;
	constexpr f32 TERMINAL = 3.0f;
	constexpr f32 BOUNCE = 3.0f;
	constexpr f32 X_RANGE = 1.0f/4.5f;
	constexpr f32 STRETCH_AMOUNT = 0.2f;
}

Ball::Ball() {
	m_center.x = (0.5f + Random::rand_float(-X_RANGE, X_RANGE))*Global.world_w;
	m_center.y = -RADIUS*2.0f;
}

Ball::State Ball::tick(f32 dt, const Crusher &crusher) {
	m_vel += GRAVITY*dt;
	if (m_vel > TERMINAL) m_vel = TERMINAL;

	m_center.y += m_vel;

	Rectangle crush_left, crush_right;
	crusher.get_rects(crush_left, crush_right);

	State result = State::Alive;

	if (m_center.y > crush_left.y + crush_left.height) {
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
				m_vel = BOUNCE*dir;
			}
		}
	}

	return result;
}

void Ball::draw() const {
	f32 stretch = m_vel/TERMINAL*STRETCH_AMOUNT;
	f32 h_radius = RADIUS*(1.0f - stretch);
	f32 v_radius = RADIUS*(1.0f + stretch);
	DrawEllipseV(m_center, h_radius, v_radius, RED);
}


///////////////////////////////////////////////////////////
// MANAGER
///////////////////////////////////////////////////////////
namespace {
	constexpr f32 SPAWN_TIME = 1.5f;
}

bool Ball_Manager::tick(f32 dt) {
	m_spawn_timer -= dt;
	if (m_spawn_timer <= 0.0f) {
		m_spawn_timer = SPAWN_TIME;
		m_balls.push_back(Ball());
	}

	bool any_escaped = false;

	for (size_t i = 0; i < m_balls.size(); i++) {
		Ball::State state = m_balls[i].tick(dt, m_crusher);
		switch (state) {
		case Ball::State::Alive: break;

		case Ball::State::Crushed: {
			// unordered remove
			m_balls[i] = m_balls.back();
			m_balls.pop_back();
			i--;

			i32 index = Random::rand_int(0, 4);
			Audio::play_sound(Sound_ID(i32(Sound_ID::Ball_Crushed_1) + index));

			Global.score++;
		} break;

		case Ball::State::Escaped: any_escaped = true; break;
		}
	}

	return any_escaped;
}

void Ball_Manager::draw() {
	for (const Ball &ball : m_balls) {
		ball.draw();
	}
}
