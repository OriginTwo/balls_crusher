#pragma once

#include "../core/define.h"
#include "input.h"
#include "particle.h"

#include <raylib.h>

class Crusher {
public:
	Crusher();

	void get_rects(Rectangle &left, Rectangle &right) const;
	// return true if just closed
	bool tick(f32 dt, Buffered_Input &input);
	void draw(Vector2 offset) const;
	void draw_particle(Vector2 offset) const {
		m_particle.draw(offset);
	}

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

	Particle::Spark_Emitter m_particle;
};
