#pragma once

#include "define.h"

class Crusher {
public:
	void tick(f32 dt);
	void draw();

private:
	static constexpr i32 s_XPAD = 10;
	static constexpr f32 s_WIDTH = 0.12f;
	static constexpr f32 s_HEIGHT = 0.11f;
	static constexpr f32 s_CLOSED_DURATION = 0.15f;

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
