#include <raylib.h>
#include <raymath.h>

#include "define.h"
#include "global.h"
#include "easing.h"
#include "input.h"
#include "asset.h"
#include "crusher.h"

namespace {
	constexpr f32 WIDTH = 90.0f;
	constexpr f32 HEIGHT = 110.0f;
	constexpr f32 SPEED = 7.5f;  // takes '1/SPEED' second to close/open
	constexpr f32 CLOSED_DURATION = 0.15f;
}

void Crusher::tick(f32 dt) {
	if (
		m_state == Crusher::State::Idle ||
		(m_state == Crusher::State::Openning && m_crush_ratio < 0.6f)
	) {
		if (Input::consume()) m_state = Crusher::State::Closing;
	}

	switch (m_state) {
	case Crusher::State::Idle: break;

	case Crusher::State::Closing: {
		m_crush_ratio += dt*SPEED;
		if (m_crush_ratio >= 1.0f) {
			m_state = Crusher::State::Closed;
			m_crush_ratio = 1.0f;
			m_closed_timer = 0.0f;
			PlaySound(Asset::get_sound(Sound_ID::Crusher_Impact));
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
	get_rects(left, right);
	DrawRectangleRec(left, {200, 200, 200, 255});
	DrawRectangleRec(right, {200, 200, 200, 255});
}

void Crusher::get_rects(Rectangle &left, Rectangle &right) const {
	f32 width = Lerp(WIDTH, Global.world_w/2.0f, Ease::cubic_in(m_crush_ratio));
	f32 y = Global.world_h*0.75f - HEIGHT/2.0f;

	left = {0.0f, y, width, HEIGHT};
	right = {Global.world_w - width, y, width, HEIGHT};
}
