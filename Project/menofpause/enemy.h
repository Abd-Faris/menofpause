#pragma once
#include "cprocessing.h"
struct enemy {
	int x;
	int y;
	int movementX;
	int movementY;
};
void enemytest(struct enemy* pos, int mapS, int map[], int mapX);
int collisionenemy(CP_Vector* player, int size, struct enemy* pos);
void pauseenemy(struct enemy* pos, int mapS);