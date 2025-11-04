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
	1,1,0,1,0,1,0,0,0,0,0,0,0,1,1,1,
	1,0,0,1,0,1,0,0,0,0,0,0,0,3,5,1,
	1,0,0,1,0,0,0,0,0,0,0,0,0,1,1,1,
	1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
	1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
	1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,

};
CP_Vector playerpos, gatepos, endpos;

//sets spawn coords
struct Position home1 = {0};

//KEYS
int playerKeys1; //num of keys player has
#define KEYS (1) //change this to match num of keys in level
struct Position level1K[KEYS] = {
	{ 750.0f, 350.0f, 1 },
};

void Level_1_Init(void)
{
	
	playerKeys1 = 0;
	home1.x = 150;
	home1.y = 450;

	playerpos = CP_Vector_Set(home1.x, home1.y);

	//keypos = CP_Vector_Set(750, 350);

	gatepos = CP_Vector_Set(1350, 450);
		
	endpos = CP_Vector_Set(1450, 450);
}


void Level_1_Update(void)
{
	CP_Graphics_ClearBackground(CP_Color_Create(128, 128, 128, 255));
	drawmap(map1, &map1X, &map1Y, &map1S);

	// --------------------------- DRAWING ------------------------
	// Keys
	for (int i = 0; i < KEYS; i++) {
		drawkeygame(&playerpos, &(level1K[i]), &map1S, &playerKeys1);
	}
	// Lock
	if (playerKeys1) drawkeyabove(&playerpos, &map1S);





	//drawgate(&gatepos, &map1S);
	//drawgend(&endpos, &map1S);
	playerGame(&playerpos, map1S, map1, map1X, &playerKeys1);
	levelNext(&playerpos, map1S, map1, map1X);
	// Return to debug menu if Q is pressed
	if (CP_Input_KeyDown(KEY_Q)) 
	{
		reset_game();
		player_death(level1K, KEYS);
		CP_Engine_SetNextGameState(New_Main_Menu_Init, New_Main_Menu_Update, New_Main_Menu_Exit); // go to game state
	}
}

void Level_1_Exit(void)
{

}