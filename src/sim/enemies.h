#pragma once

#include <vector>

class Enemies {

public:
	std::vector<float> health;
	std::vector<float> velX, velY;
	std::vector<float> posX, posY;
	std::vector<float> prevX, prevY;

	int count;
	int maxCount;
	
	explicit Enemies(int enemiesMaxCount) {
		maxCount = enemiesMaxCount;
		count = 0;
		health.resize(maxCount);
		velX.resize(maxCount);
		velY.resize(maxCount);
		posX.resize(maxCount);
		posY.resize(maxCount);
		prevX.resize(maxCount);
		prevY.resize(maxCount);
	}

	bool createEnemy(float startHealth, float startVelX, float startVelY, float startPosX, float startPosY);

	void removeEnemy(int index);

};