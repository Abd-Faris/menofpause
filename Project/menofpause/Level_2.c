#pragma once

#include "cprocessing.h"
#include "utils.h"
#include "control.h"
#include "enemy.h"
#include "Levels.h"
#include "newmainmenu.h"
#include <stdio.h>

//int dir2 = 0, dir21=1;
CP_Vector playerpos, enemypos, gatepos, endpos, enemypos2, temp;
int map2X = 16, map2Y = 9, map2S = 100;
int map2[] =
{
	1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
	1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
	1,0,0,0,0,0,0,0,0,0,0,0,0,0,7,1,
	1,0,0,0,0,0,0,0,0,0,0,0,0,0,4,1,
	1,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,
	1,0,0,0,0,0,0,0,0,0,0,0,3,0,5,1,
	1,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,
	1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
	1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,

};

//KEYS
int playerKeys2; //num of keys player has
#define KEYS2 (1) //change this to match num of keys in level
struct Position level2K[KEYS2] = {
	{ 1450.0f, 350.0f, 1 },
};
struct enemy enemylvl2[2] = {
	{1050, 450, 3, 0},
	{950, 450, 3, 1},
};
#define CP2 (1)
struct Position chkpt2[CP2] = {
	{ 1450.0f, 250.0f },
};

void Level_2_Init(void)
{
	playerKeys2 = 0;

	playerpos = CP_Vector_Set(150, 450);

	//enemypos = CP_Vector_Set(1050, 350);

	//enemypos2 = CP_Vector_Set(850, 350);

	//keypos = CP_Vector_Set(1450, 350);

	gatepos = CP_Vector_Set(1350, 550);

	endpos = CP_Vector_Set(1450, 550);


}



void Level_2_Update(void)
{
	CP_Graphics_ClearBackground(CP_Color_Create(128, 128, 128, 255));
	
	drawmap(map2, &map2X, &map2Y, &map2S);
	
	// --------------------------- DRAWING ------------------------
	// Keys
	for (int i = 0; i < KEYS2; i++) {
		drawkeygame(&playerpos, &(level2K[i]), &map2S, &playerKeys2);
	}
	// Lock
	if (playerKeys2) drawkeyabove(&playerpos, &map2S);
	//Player
	playerGame(&playerpos, map2S, map2, map2X, &playerKeys2);
	//player(&playerpos, map2S, map2, map2X); //OLD player function
	//Endpoint
	levelNext(&playerpos, map2S, map2, map2X);

	for (int i = 0; i < 2; i++) {
		enemytest(&enemylvl2[i], map2S, map2, map2X);
		if (collisionenemy(&playerpos, map2S, &enemylvl2[i]) == 1) {
			player_death(level2K, KEYS2, &playerKeys2);
			playerpos = CP_Vector_Set(150, 450);
		};
	}
	//enemyvert(&enemypos, 70.0f, map2, map2X, &dir2);
	if (collisionenemy(&playerpos,map2, &enemypos) == 1) {
		player_death(level2K, KEYS2, &playerKeys2);
		playerpos = CP_Vector_Set(150, 450);
	};
	timer();
	
	death_count();

	levelNext(&playerpos, map2S, map2, map2X);

	// Return to debug menu if Q is pressed
	if (CP_Input_KeyDown(KEY_Q))
	{
		reset_game();
		player_death(level2K, KEYS2, &playerKeys2);
		CP_Engine_SetNextGameState(New_Main_Menu_Init, New_Main_Menu_Update, New_Main_Menu_Exit); // go to game state
	}
}

void Level_2_Exit(void)
{

}