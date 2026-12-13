#include <raylib.h>
#include <raymath.h>

#include "../core/core.h"
#include "../global.h"
#include "crusher.h"
#include "input.h"

namespace {
	constexpr f32 WIDTH = 90.0f;
	constexpr f32 HEIGHT = 110.0f;
	constexpr f32 SPEED = 7.5f;  // takes '1/SPEED' second to close/open
	constexpr f32 CLOSED_DURATION = 0.15f;
}

bool Crusher::tick(f32 dt, Buffered_Input &input) {
	if (
		m_state == Crusher::State::Idle ||
		(m_state == Crusher::State::Openning && m_crush_ratio < 0.6f)
	) {
		if (input.consume()) m_state = Crusher::State::Closing;
	}

	bool result = false;

	switch (m_state) {
	case Crusher::State::Idle: break;

	case Crusher::State::Closing: {
		m_crush_ratio += dt*SPEED;
		if (m_crush_ratio >= 1.0f) {
			Audio::play_sound(Sound_ID::Crusher_Impact);

			m_state = Crusher::State::Closed;
			m_crush_ratio = 1.0f;
			m_closed_timer = 0.0f;

			result = true;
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

	return result;
}

void Crusher::draw(Vector2 offset) const {
	Rectangle left, right;
	get_rects(left, right);
	left.x += offset.x;
	left.y += offset.y;
	right.x += offset.x;
	right.y += offset.y;
	DrawRectangleRec(left, {200, 200, 200, 255});
	DrawRectangleRec(right, {200, 200, 200, 255});
}

void Crusher::get_rects(Rectangle &left, Rectangle &right) const {
	f32 width = Lerp(WIDTH, Global.world_w/2.0f, Ease::cubic_in(m_crush_ratio));
	f32 y = Global.world_h*0.75f - HEIGHT/2.0f;

	left = {0.0f, y, width, HEIGHT};
	right = {Global.world_w - width, y, width, HEIGHT};
}
