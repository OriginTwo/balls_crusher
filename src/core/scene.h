#pragma once

#include "define.h"

class Scene {
public:
	Scene() = default;
	virtual ~Scene() = default;

	virtual void tick(f32 dt) {};
	virtual void draw() {};
	virtual void rescaled(f32 new_scale) {};
};
