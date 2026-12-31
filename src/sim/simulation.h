#pragma once

#include "enemies.h"

class Simulation {
public:
	float playerX = 0.0f, playerY = 0.0f;
	float enemySpeed = 0.0f;

	Enemies enemies;

	explicit Simulation(int maxEnemies) : enemies(maxEnemies) {}

	void update(float dt);
};
