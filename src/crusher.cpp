#include <raylib.h>
#include <raymath.h>

#include "define.h"
#include "global.h"
#include "easing.h"
#include "crusher.h"

namespace {
	constexpr f32 WIDTH = 0.12f;
	constexpr f32 HEIGHT = 0.12f;
	constexpr f32 SPEED = 6.0f;  // takes '1/SPEED' second to close/open
	constexpr f32 CLOSED_DURATION = 0.15f;
}

void Crusher::tick(f32 dt) {
	if (
		IsKeyPressed(KEY_SPACE) && (
			m_state == Crusher::State::Idle ||
			(m_state == Crusher::State::Openning && m_crush_ratio < 0.5f)
		)
	) {
		m_state = Crusher::State::Closing;
	}

	switch (m_state) {
	case Crusher::State::Idle: break;

	case Crusher::State::Closing: {
		m_crush_ratio += dt*SPEED;
		if (m_crush_ratio >= 1.0f) {
			m_state = Crusher::State::Closed;
			m_crush_ratio = 1.0f;
			m_closed_timer = 0.0f;
		}
	} break;

	case Crusher::State::Closed: {
		m_closed_timer += dt;
		if (m_closed_timer >= CLOSED_DURATION) {
			m_state = Crusher::State::Openning;
		}
	} break;

	case Crusher::State::Openning: {
		m_crush_ratio -= dt*SPEED;
		if (m_crush_ratio <= 0.0f) {
			m_state = Crusher::State::Idle;
			m_crush_ratio = 0.0;
		}
	} break;
	}
}

void Crusher::draw() const {
	Rectangle left, right;
	get_rects_ratio(left, right);
	left.x *= Global.win_size.x;
	left.y *= Global.win_size.y;
	left.width *= Global.win_size.x;
	left.height *= Global.win_size.y;
	right.x *= Global.win_size.x;
	right.y *= Global.win_size.y;
	right.width *= Global.win_size.x;
	right.height *= Global.win_size.y;
	DrawRectangleRec(left, MAGENTA);
	DrawRectangleRec(right, MAROON);
}

void Crusher::get_rects_ratio(Rectangle &left, Rectangle &right) const {
	f32 width = Lerp(WIDTH, 0.5f, Ease::cubic_in(m_crush_ratio));
	f32 y = 0.75f - HEIGHT/2.0f;

	left = {0.0f, y, width, HEIGHT};
	right = {1.0f - width, y, width, HEIGHT};
}
