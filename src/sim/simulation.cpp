#include "sim/simulation.h"
#include <cmath>

void Simulation::update(float dt)
{

	for (int i = 0; i < enemies.count; i++)
	{
		// Copy previous position
		enemies.prevX[i] = enemies.posX[i];
		enemies.prevY[i] = enemies.posY[i];

		// Calculate direction to player
		const float dirX = playerX - enemies.posX[i];
		const float dirY = playerY - enemies.posY[i];

		// Apply velocity
		if (dirX == 0 && dirY == 0) {
			enemies.velX[i] = 0;
			enemies.velY[i] = 0;
		}
		else {
			const float dirAux = dirX * dirX + dirY * dirY;
			const float norm = std::sqrt(dirAux);
			enemies.velX[i] = (dirX / norm) * enemySpeed;
			enemies.velY[i] = (dirY / norm) * enemySpeed;
		}

		// Move enemy
		enemies.posX[i] += enemies.velX[i] * dt;
		enemies.posY[i] += enemies.velY[i] * dt;
	}
}
