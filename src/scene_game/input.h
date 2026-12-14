#pragma once

#include "../core/define.h"

#include <array>

class Buffered_Input {
public:
	void tick();
	bool consume();
	void clear();

private:
	// timestamp
	std::array<f64, 32> m_buffer;
	i32 m_front = 0;
	i32 m_size = 0;
};
