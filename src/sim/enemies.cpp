#include "enemies.h"

#include <cassert>

bool Enemies::createEnemy(float startHealth, float startPosX, float startPosY) {
	if(count >= maxCount) {
		return false;
	}
	health[count] = startHealth;
	posX[count] = startPosX;
	posY[count] = startPosY;
	prevX[count] = startPosX;
	prevY[count] = startPosY;
	velX[count] = 0;
	velY[count] = 0;
	count++;
	return true;
}

void Enemies::removeEnemy(int index)
{
	assert(index >= 0 && index < count);

	count--;
	health[index] = health[count];
	velX[index] = velX[count];
	velY[index] = velY[count];
	posX[index] = posX[count];
	posY[index] = posY[count];
	prevX[index] = prevX[count];
	prevY[index] = prevY[count];
}
