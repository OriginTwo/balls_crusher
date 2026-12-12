#pragma once

#include <random>

#include "define.h"

class Random {
public:
	static void init() {
		std::random_device rd;
		std::seed_seq seed{rd(), rd(), rd(), rd(), rd(), rd(), rd(), rd()};
		s_rng.seed(seed);
	}

	static f32 rand_float() {
		return f32(s_dist(s_rng))/f32(std::numeric_limits<u32>::max());
	}

	static f32 rand_float(f32 min, f32 max) {
		return rand_float()*(max - min) + min;
	}

private:
	inline static std::mt19937 s_rng;
	inline static std::uniform_int_distribution<std::mt19937::result_type> s_dist;
};
