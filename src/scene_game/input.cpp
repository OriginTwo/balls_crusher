#include <array>

#include <raylib.h>

#include "../core/define.h"
#include "input.h"

namespace {
	constexpr f64 BUFFERED_DURATION = 0.15;
}

std::array<f64, 32> Input::s_buffer;
i32 Input::s_front = 0;
i32 Input::s_size = 0;

void Input::tick() {
	f64 now = GetTime();

	if (IsKeyPressed(KEY_SPACE)) {
		s_buffer[(s_front + s_size)%32] = now;
		s_size++;
	}

	for (i32 i = 0; i < s_size; i++) {
		if (now - s_buffer[(s_front + i)%32] > BUFFERED_DURATION) {
			s_front++;
			s_size--;
			i--;
		}
	}
}

bool Input::consume() {
	bool result = false;
	if (s_size > 0) {
		s_front++;
		s_size--;
		result = true;
	}
	return result;
}
