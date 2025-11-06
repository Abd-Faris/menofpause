#pragma once
#include "cprocessing.h"
struct enemy {
	int x;
	int y;
	int movementX;
	int movementY;
};
void enemyvert(CP_Vector* enemy, int size, int map[], int mapX, int *dir);
void enemytest(struct enemy* pos, int mapS, int map[], int mapX);
int collisionenemy(CP_Vector* player, float size, struct enemy* pos);