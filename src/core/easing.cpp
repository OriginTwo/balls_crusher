#include "easing.h"

namespace Ease {
	f32 cubic_in(f32 n) {
		return n*n*n;
	}

	f32 cubic_out(f32 n) {
		f32 x = 1.0f - n;
		return 1.0f - x*x*x;
	}
};
