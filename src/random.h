#pragma once

#include <random>

#include "define.h"

class Random {
public:
	Random() = delete;

	static void init() {
		std::random_device rd;
		std::seed_seq seed{rd(), rd(), rd(), rd(), rd(), rd(), rd(), rd()};
		s_rng.seed(seed);
	}

	static f32 rand_float() {
		return s_dist(s_rng);
	}

	static f32 rand_float(f32 min, f32 max) {
		return rand_float()*(max - min) + min;
	}

private:
	inline static std::mt19937 s_rng;
	inline static std::uniform_real_distribution<f32> s_dist{0.0f, 1.0f};
};
