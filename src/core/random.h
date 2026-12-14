#pragma once

#include "define.h"

#include <random>

class Random {
public:
	Random() = delete;

	static void init() {
		std::random_device rd;
		std::seed_seq seed{rd(), rd(), rd(), rd(), rd(), rd(), rd(), rd()};
		s_rng.seed(seed);
	}

	static f32 rand_float() {
		return s_dist_real(s_rng);
	}

	static f32 rand_float(f32 min, f32 max) {
		return rand_float()*(max - min) + min;
	}

	static i32 rand_int() {
		return s_dist_int(s_rng);
	}

	static i32 rand_int(i32 min, i32 max) {
		i32 M = max - min;
		return ((rand_int()%M) + M)%M + min;
	}

private:
	inline static std::mt19937 s_rng;
	inline static std::uniform_real_distribution<f32> s_dist_real{0.0f, 1.0f};
	inline static std::uniform_int_distribution<u32> s_dist_int;
};
