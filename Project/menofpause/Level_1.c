#pragma once

#include "cprocessing.h"
#include "utils.h"
#include "control.h" //player(), levelNext()
#include "enemy.h"
#include "Levels.h" //drawmap(), drawkey(), drawgate(), drawgend()
#include "newmainmenu.h"

int dir1 = 0, key = 0;
int map1X = 16, map1Y = 9, map1S = 100;
int map1[] =
{
	1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
	1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
	1,1,0,0,0,1,1,1,1,1,1,1,1,1,1,1,
	1,1,0,1,0,1,0,0,4,0,0,0,0,1,1,1,
	1,0,0,1,0,1,0,0,0,0,0,0,0,3,5,1,
	1,0,0,1,0,0,0,0,0,0,0,0,0,1,1,1,
	1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
	1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
	1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,

};
CP_Vector playerpos, keypos, gatepos, endpos;

void Level_1_Init(void)
{
	
	

	playerpos = CP_Vector_Set(150, 450);

	keypos = CP_Vector_Set(750, 350);

	gatepos = CP_Vector_Set(1350, 450);
		
	endpos = CP_Vector_Set(1450, 450);
}


void Level_1_Update(void)
{
	CP_Graphics_ClearBackground(CP_Color_Create(128, 128, 128, 255));
	drawmap(map1, &map1X, &map1Y, &map1S);

	//drawkey(&keypos, &map1S);
	//drawgate(&gatepos, &map1S);
	//drawgend(&endpos, &map1S);
	player(&playerpos, map1S, map1, map1X);
	key_collide(&playerpos, map1S, map1, map1X);
	levelNext(&playerpos, map1S, map1, map1X);
	// Return to debug menu if Q is pressed
	if (CP_Input_KeyDown(KEY_Q)) 
	{
		CP_Engine_SetNextGameState(New_Main_Menu_Init, New_Main_Menu_Update, New_Main_Menu_Exit); // go to game state
	}
}

void Level_1_Exit(void)
{

}