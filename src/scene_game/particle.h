#pragma once

#include "../core/define.h"

#include <raylib.h>

#include <vector>

namespace Particle {
	struct Particle {
		f32 life_time;
		f32 alive_time;
		Color color;

		Vector2 pos;
		Vector2 vel;
		f32 size;
	};

	class Emitter {
	public:
		struct Desc {
			f32 gravity;
			f32 min_life_time;
			f32 max_life_time;
			f32 min_speed;
			f32 max_speed;
			f32 min_size;
			f32 max_size;
			Color base_color;
			f32 hue_range;
			f32 sat_range;
		};

		void set_desc(Desc desc);
		void emit(Vector2 pos, i32 count);
		void emit(Vector2 pos, i32 count, Color color);
		void tick(f32 dt);
		virtual void draw(Vector2 offset) const = 0;

	protected:
		Desc m_desc;
		Vector3 m_base_hsv;
		std::vector<Particle> m_particles;

	private:
		void spawn(Vector2 pos, Vector3 base_color);
	};

	class Circle_Emitter : public Emitter {
	public:
		void draw(Vector2 offset) const override;
	};

	class Spark_Emitter : public Emitter {
	public:
		void draw(Vector2 offset) const override;
	};
}
