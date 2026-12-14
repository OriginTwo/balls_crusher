#include "../core/random.h"
#include "particle.h"

#include <raymath.h>

namespace Particle {
	void Emitter::set_desc(Desc desc) {
		m_desc = desc;
		m_base_hsv = ColorToHSV(desc.base_color);
		if (m_base_hsv.y < desc.sat_range) {
			m_base_hsv.y = desc.sat_range;
		}
	}

	void Emitter::emit(Vector2 pos, i32 count) {
		while (count--) {
			spawn(pos, m_base_hsv);
		}
	}

	void Emitter::emit(Vector2 pos, i32 count, Color color) {
		Vector3 base_hsv = ColorToHSV(color);
		if (base_hsv.y < m_desc.sat_range) {
			base_hsv.y = m_desc.sat_range;
		}

		while (count--) {
			spawn(pos, base_hsv);
		}
	}

	void Emitter::tick(f32 dt) {
		for (auto p = m_particles.begin(); p != m_particles.end();) {
			p->alive_time += dt;

			if (p->alive_time >= p->life_time) {
				// keep the order, don't want draw order to change
				p = m_particles.erase(p);
				continue;
			}

			p->vel.y += m_desc.gravity*dt;
			p->pos += p->vel*dt;
			++p;
		}
	}

	void Emitter::spawn(Vector2 pos, Vector3 base_hsv) {
		Particle p;
		p.life_time = Random::rand_float(m_desc.min_life_time, m_desc.max_life_time);
		p.pos = pos;
		p.vel = Random::rand_float(m_desc.min_speed, m_desc.max_speed)*Vector2Normalize({
			Random::rand_float()*2.0f - 1.0f,
			Random::rand_float()*2.0f - 1.0f
		});
		p.size = Random::rand_float(m_desc.min_size, m_desc.max_size);

		f32 hue = base_hsv.x + Random::rand_float(-m_desc.hue_range, m_desc.hue_range);
		f32 sat = base_hsv.y + Random::rand_float(-m_desc.sat_range, m_desc.sat_range);
		p.color = ColorFromHSV(hue, sat, base_hsv.z);

		m_particles.push_back(p);
	}

	void Circle_Emitter::draw(Vector2 offset) const {
		for (const Particle &p : m_particles) {
			f32 size = p.size*(1.0f - p.alive_time/p.life_time);
			DrawCircleV(p.pos + offset, size, p.color);
		}
	}

	void Spark_Emitter::draw(Vector2 offset) const {
		for (const Particle &p : m_particles) {
			f32 size = p.size*(1.0f - p.alive_time/p.life_time);
			f32 angle = Vector2Angle(Vector2{0.0f, -1.0f}, p.vel);
			Vector2 pos = p.pos + offset;
			Vector2 head = pos + Vector2Rotate({0.0f, -size*1.4f}, angle);
			Vector2 left = pos + Vector2Rotate({-size, 0.0f}, angle);
			Vector2 tail = pos + Vector2Rotate({0.0f, size*3.0f}, angle);
			Vector2 right = pos + Vector2Rotate({size, 0.0f}, angle);
			DrawTriangle(head, left, tail, p.color);
			DrawTriangle(tail, right, head, p.color);
		}
	}
}
