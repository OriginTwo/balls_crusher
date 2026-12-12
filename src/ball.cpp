#include <raylib.h>
#include <raymath.h>

#include "define.h"
#include "global.h"
#include "random.h"
#include "crusher.h"
#include "ball.h"

namespace {
	// factor of window width
	constexpr f32 RADIUS = 0.06f;
	constexpr f32 GRAVITY = 0.002f;
	constexpr f32 TERMINAL = 0.004f;
	constexpr f32 BOUNCE = 0.003f;
}

Ball::Ball() {
	m_center.x = 0.5f + Random::rand_float(-1.0f/6.0f, 1.0f/6.0f);
	m_center.y = -0.1f;
}

bool Ball::tick(f32 dt, const Crusher &crusher) {
	m_vel += GRAVITY*dt;
	if (m_vel > TERMINAL) m_vel = TERMINAL;

	m_center.y += m_vel;

	
/* NOTE: CRUSHING LOGIC
if bottom_y > threshold:
	if collide_left || collide_right:
		if center_y < threshold:
			bounce_up()
		else:
			get_pushed_by_crusher()

		if collide_left && collide_right:
			crushed()
*/


	Rectangle crush_left, crush_right;
	crusher.get_rects_ratio(crush_left, crush_right);

	bool alive = true;

	if (m_center.y + RADIUS > crush_left.y) {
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
					// crushed
					alive = false;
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

	return alive;
}

void Ball::draw() const {
	DrawCircleV(m_center*Global.win_size, Global.win_size.x*RADIUS, RED);

	Rectangle ball_rect = {
		m_center.x - RADIUS,
		m_center.y - RADIUS,
		RADIUS*2.0f,
		RADIUS*2.0f,
	};
	ball_rect.x *= Global.win_size.x;
	ball_rect.y *= Global.win_size.y;
	ball_rect.width *= Global.win_size.x;
	ball_rect.height *= Global.win_size.x;
	DrawRectangleLinesEx(ball_rect, 2.0f, WHITE);
}


///////////////////////////////////////////////////////////
// MANAGER
///////////////////////////////////////////////////////////
namespace {
	constexpr f32 SPAWN_TIME = 1.5f;
}

void Ball_Manager::tick(f32 dt) {
	m_spawn_timer -= dt;
	if (m_spawn_timer <= 0.0f) {
		m_spawn_timer = SPAWN_TIME;
		m_balls.push_back(Ball());
	}

	for (size_t i = 0; i < m_balls.size(); i++) {
		if (!m_balls[i].tick(dt, m_crusher)) {
			// unordered remove
			m_balls[i] = m_balls.back();
			m_balls.pop_back();
			i--;
		}
	}
}

void Ball_Manager::draw() {
	for (const Ball &ball : m_balls) {
		ball.draw();
	}
}
