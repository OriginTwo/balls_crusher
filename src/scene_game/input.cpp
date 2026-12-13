#include <array>

#include <raylib.h>

#include "../core/define.h"
#include "input.h"

namespace {
	constexpr f64 BUFFERED_DURATION = 0.15;
}

void Buffered_Input::tick() {
	f64 now = GetTime();

	if (IsKeyPressed(KEY_SPACE)) {
		m_buffer[(m_front + m_size)%32] = now;
		m_size++;
	}

	for (i32 i = 0; i < m_size; i++) {
		if (now - m_buffer[(m_front + i)%32] > BUFFERED_DURATION) {
			m_front++;
			m_size--;
			i--;
		}
	}
}

bool Buffered_Input::consume() {
	bool result = false;
	if (m_size > 0) {
		m_front++;
		m_size--;
		result = true;
	}
	return result;
}

void Buffered_Input::clear() {
	m_front = 0;
	m_size = 0;
}
