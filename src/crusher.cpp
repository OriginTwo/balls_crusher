#include <raylib.h>
#include <raymath.h>

#include "easing.h"
#include "crusher.h"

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
		m_crush_ratio += dt*5.0f;
		if (m_crush_ratio >= 1.0f) {
			m_state = Crusher::State::Closed;
			m_crush_ratio = 1.0f;
			m_closed_timer = 0.0f;
		}
	} break;

	case Crusher::State::Closed: {
		m_closed_timer += dt;
		if (m_closed_timer >= s_CLOSED_DURATION) {
			m_state = Crusher::State::Openning;
		}
	} break;

	case Crusher::State::Openning: {
		m_crush_ratio -= dt*5.0f;
		if (m_crush_ratio <= 0.0f) {
			m_state = Crusher::State::Idle;
			m_crush_ratio = 0.0;
		}
	} break;
	}
}

void Crusher::draw() {
	f32 win_w = f32(GetScreenWidth());
	f32 win_h = f32(GetScreenHeight());
	i32 width = i32(Lerp(s_WIDTH, 0.5f, Ease::cubic_in(m_crush_ratio))*win_w) + s_XPAD;
	i32 height = i32(win_h*s_HEIGHT);
	i32 y = i32(win_h*0.75f) - height/2;
	DrawRectangle(-s_XPAD, y, width, height, MAGENTA);
	DrawRectangle(i32(win_w) - width, y, width, height, MAROON);
}
