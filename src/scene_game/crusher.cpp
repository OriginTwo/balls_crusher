#include "../core/core.h"
#include "../global.h"
#include "crusher.h"

#include <raymath.h>

namespace {
	constexpr f32 WIDTH = 90.0f;
	constexpr f32 HEIGHT = 110.0f;
	constexpr f32 SPEED = 7.5f;  // takes '1/SPEED' second to close/open
	constexpr f32 CLOSED_DURATION = 0.15f;
}

Crusher::Crusher() {
	Particle::Emitter::Desc desc;
	desc.gravity = 0.0f;
	desc.min_life_time = 0.2f;
	desc.max_life_time = 0.4f;
	desc.min_speed = 500.0f;
	desc.max_speed = 700.0f;
	desc.min_size = 8.0f;
	desc.max_size = 16.0f;
	desc.base_color = {240, 153, 86, 255};
	desc.hue_range = 16.0f;
	desc.sat_range = 0.1f;
	m_particle.set_desc(desc);
}

bool Crusher::tick(f32 dt, Buffered_Input &input) {
	m_particle.tick(dt);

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

			Rectangle left, right;
			get_rects(left, right);
			m_particle.emit({
				left.x + left.width,
				left.y + left.height/2.0f + (Random::rand_float()*2.0f - 1.0f)*left.height/6.0f
			}, 12);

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
