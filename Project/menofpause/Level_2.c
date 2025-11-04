#pragma once

#include "cprocessing.h"
#include "utils.h"
#include "control.h"
#include "enemy.h"
#include "Levels.h"

int dir2 = 0;
CP_Vector playerpos, enemypos, keypos, gatepos, endpos;
int map2X = 16, map2Y = 9, map2S = 100;
int map2[] =
{
	1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
	1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
	1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
	1,0,0,0,0,0,0,0,0,0,0,0,0,0,4,1,
	1,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,
	1,0,0,0,0,0,0,0,0,0,0,0,3,0,5,1,
	1,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,
	1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
	1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,

};
void Level_2_Init(void)
{
	playerpos = CP_Vector_Set(150, 450);

	enemypos = CP_Vector_Set(1050, 350);

	keypos = CP_Vector_Set(1450, 350);

	gatepos = CP_Vector_Set(1350, 550);

	endpos = CP_Vector_Set(1450, 550);


}


void Level_2_Update(void)
{
	CP_Graphics_ClearBackground(CP_Color_Create(128, 128, 128, 255));
	drawmap(map2, &map2X, &map2Y, &map2S);
	
	//drawkey(&keypos, &map2S);
	//drawgate(&gatepos, &map2S);
	//drawgend(&endpos, &map2S);
	enemyvert(&enemypos, 70.0f, map2, map2X, &dir2);
	player(&playerpos, map2S, map2, map2X);
	if (collisionenemy(&playerpos, 100, &enemypos) == 1) {
		playerpos = CP_Vector_Set(150, 450);
	};
	levelNext(&playerpos, map2S, map2, map2X);
	if (CP_Input_KeyDown(KEY_Q)) CP_Engine_SetNextGameState(Level_Menu_Init, Level_Menu_Update, Level_Menu_Exit);; // go to game state
}

void Level_2_Exit(void)
{

}