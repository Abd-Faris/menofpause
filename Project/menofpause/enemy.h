#pragma once
// -----------------------------Gloomy's Escape----------------------------- //
// File:	enemy.c
// Authors:	[Men of Pause]
// Brief:	This file contains the function declarations involved in enemy
//			movement and collision
// 
// ------------------------------------------------------------------------- //


// include needed files
#include "cprocessing.h"
// struct for enemy movement data
struct enemy {
	int x;
	int y;
	int movementX;
	int movementY;
};

void enemytest(struct enemy* pos, int mapS, int map[], int mapX);
int collisionenemy(CP_Vector* player, int size, struct enemy* pos);
void pauseenemy(struct enemy* pos, int mapS);