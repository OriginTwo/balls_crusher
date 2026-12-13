#pragma once

#include "define.h"

class Scene {
public:
	Scene() = default;
	virtual ~Scene() = default;

	virtual void tick(f32 dt) {};
	virtual void draw() {};
};
