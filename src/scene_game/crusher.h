#pragma once

#include <raymath.h>

#include "../core/define.h"
#include "input.h"

class Crusher {
public:
	// return true if just closed
	bool tick(f32 dt, Buffered_Input &input);
	void draw(Vector2 offset) const;
	void get_rects(Rectangle &left, Rectangle &right) const;

private:
	enum class State {
		Idle,
		Closing,
		Closed,
		Openning,
	};

	State m_state = State::Idle;
	f32 m_crush_ratio = 0.0f;
	f32 m_closed_timer = 0.0f;
};
