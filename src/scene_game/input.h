#pragma once

#include <array>

#include "../core/define.h"

class Input {
public:
	Input() = delete;

	static void tick();
	static bool consume();

private:
	// timestamp
	static std::array<f64, 32> s_buffer;
	static i32 s_front;
	static i32 s_size;
};
