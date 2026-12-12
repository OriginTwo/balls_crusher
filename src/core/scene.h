#pragma once

#include "define.h"

class Scene {
public:
	virtual ~Scene() = default;

	virtual void enter() = 0;
	virtual void leave() = 0;
	virtual void tick(f32 dt) = 0;
	virtual void draw() = 0;
	virtual void rescaled(f32 new_scale) = 0;
};
