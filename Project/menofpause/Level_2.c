#pragma once

#include "cprocessing.h"
#include "utils.h"
#include "control.h"
#include "enemy.h"
#include "Levels.h"
#include "Levels_Var.h"
#include "newmainmenu.h"
#include <stdio.h>
#include "lose.h"

//int dir2 = 0, dir21=1;
extern lives;
CP_Vector playerpos, enemypos, gatepos, endpos, enemypos2, temp;
int map2X = 16, map2Y = 9, map2S = 100;
extern BOOL isMenu;
int map2[] =
{
	1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
	1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
	1,0,0,0,0,0,0,0,0,0,0,0,0,0,7,1,
	1,0,0,0,0,0,0,0,0,0,0,0,0,0,4,1,
	1,0,0,0,0,0,0,0,0,0,0,1,1,1,1,1,
	1,0,0,0,0,0,0,0,0,0,0,0,3,0,6,1,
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
#define PORT2 (1)
struct Portal portal2[PORT2] = {
	{{150.0f, 250.0f}, {550.0f, 250.0f}},
};
float cooldown;
struct Position* home2;

void Level_2_Init(void)
{
	home2 = fetchHome();
	home2->x = 150;
	home2->y = 450;
	playerKeys2 = 0;

	playerpos = CP_Vector_Set(home2->x, home2->y);
	cooldown = 0;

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
	
	// --------------------------- DRAWING ------------------------ //
	// Keys on Map
	for (int i = 0; i < KEYS2; i++) {
		drawkeygame(&playerpos, &(level2K[i]), &map2S, &playerKeys2);
	}
	// Key Above Player
	if (playerKeys2) drawkeyabove(&playerpos, &map2S);
	//Portals
	drawportal(&playerpos, portal2, PORT2, map2S, &cooldown);
	//Checkpoint
	cp_collide(&playerpos, home2, map2S, map2, map2X);
	//Endpoint
	levelNext(&playerpos, map2S, map2, map2X);
	//Enemy
	for (int i = 0; i < 2; i++) {
		enemytest(&enemylvl2[i], map2S, map2, map2X);
		if (collisionenemy(&playerpos, map2S, &enemylvl2[i]) == 1) {
			player_death(&playerpos, level2K, KEYS2, &playerKeys2);
			//playerpos = CP_Vector_Set(150, 450);
		};
	}
	//Player - ALWAYS LAST TO BE PRINTED
	if (isMenu == FALSE) {
		playerGame(&playerpos, map2S, map2, map2X, &playerKeys2);
	}
	
	// -------------- ADMIN MECHANICS -------------- //
	//Time
	timer();
	//Deaths
	death_count();

	int exit = escape(&isMenu, &playerpos);

	if (exit == 1) {
		reset_game();
		player_death(&playerpos, level2K, KEYS2, &playerKeys2);
		CP_Engine_SetNextGameState(New_Main_Menu_Init, New_Main_Menu_Update, New_Main_Menu_Exit);
	}

	if (lives == 0) {
		CP_Engine_SetNextGameState(lose_Init, lose_Update, lose_Exit);
	}

	// Return to debug menu if Q is pressed
	if (CP_Input_KeyDown(KEY_Q))
	{
		reset_game();
		//CP_Engine_SetNextGameState(Level_Menu_Init, Level_Menu_Update, Level_Menu_Exit); // go to game state
		CP_Engine_SetNextGameState(giveup_Init, giveup_Update, giveup_Exit);

	}
}

void Level_2_Exit(void)
{

}