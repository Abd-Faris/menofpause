// -----------------------------Gloomy's Escape----------------------------- //
// File:	Level_1.c
// Authors:	[Men of Pause]
// Brief:	This file contains Level Test(user made levels)
// 
// ------------------------------------------------------------------------- //

// ------INCLUDE FILES------------------------------------------------------ //
#include <stdio.h>
#include <stdlib.h>
#include "cprocessing.h"
#include "control.h"
#include "enemy.h"
#include "Levels.h"
#include "Levels_Var.h"
#include "newmainmenu.h"

// Global Variables
int map0[MAX_MAP_SIZE] = { 0 };
int mapS0, mapX0, mapY0;
CP_Sound bgTestmusic = NULL;
extern BOOL isMenu;
int cooldown0;
int playerKeys0;

void Level_Test_Init(void)
{
	// ---------LOAD ASSETS------------------------------------------------- //

	// Tutorial Images
	bgTestmusic = CP_Sound_LoadMusic("Assets/music/background.wav");
	CP_Sound_PlayMusic(bgTestmusic);

	// ---------READS MAP FROM FILE----------------------------------------- //
	FILE* mapfile = fopen(mapfilename, "r");  //change number beside map for levels
	fread(map0, sizeof(int), MAX_MAP_SIZE, mapfile);
	fclose(mapfile);

	// ---------INITIALISES VARIABLES--------------------------------------- //

	//	Resets Map Scale, Initialises number of tiles in X and Y directions
	mapS0 = 100;
	mapX0 = 1600 / mapS0;
	mapY0 = 900 / mapS0;

	//	Resets Player Position
	userinfo.id = 0;
	userinfo.position.x = -1000;
	userinfo.position.y = -1000;
	playerKeys0 = 0;

	//	Resets Number of Keys the player has
	keyinfo[keycount].x = -1000;
	keyinfo[keycount].y = -1000;

	//	Resets Number of Gates on the map
	gateinfo[gatecount].id = 0;
	gateinfo[gatecount].position.x = -1000;
	gateinfo[gatecount].position.y = -1000;
	
	//	Resets Endpoint Information
	endinfo.id = 0;
	endinfo.position.x = -1000;
	endinfo.position.y = 1000;

	//	Resets Number of Enemies
	enemyinfo[enemycount].x = -1000;
	enemyinfo[enemycount].y = -1000;

	//	Counts Number of Assets from map array and assigns to array of structs
	for (int y = 0; y < mapY0; y++) {//		Cycles thru Row
		for (int x = 0; x < mapX0; x++) {//	Cycles thru Column
			//	Finds and Stores Position of Player
			if (map0[(y * mapX0 + x)] == user) {
				userinfo.id += 1;
				userinfo.position.x = (x * (float)mapS0) + (float)mapS0 / 2;
				userinfo.position.y = (y * (float)mapS0) + (float)mapS0 / 2;
				++usercount;
			}
			//	Finds and Stores Position of All gates
			if (map0[(y * mapX0 + x)] == gate) {
				gateinfo[gatecount].id += 1;
				gateinfo[gatecount].position.x = (x * (float)mapS0) + (float)mapS0 / 2;
				gateinfo[gatecount].position.y = (y * (float)mapS0) + (float)mapS0 / 2;
				++gatecount;
			}
			//	Finds and Stores Position of All Keys
			if (map0[(y * mapX0 + x)] == key) {
				keyinfo[keycount].x = (x * (float)mapS0) + (float)mapS0 / 2;
				keyinfo[keycount].y = (y * (float)mapS0) + (float)mapS0 / 2;
				keyinfo[keycount].print = 1;
				++keycount;
			}
			//	Finds and Stores Position of All Enemies
			if ((map0[(y * mapX0 + x)]/100) == enemy) {
				enemyinfo[enemycount].x = (x * mapS0) + mapS0 / 2;
				enemyinfo[enemycount].y = (y * mapS0) + mapS0 / 2;
				enemyinfo[enemycount].movementX = ((map0[(y * mapX0 + x)] % 100)) / 10;
				enemyinfo[enemycount].movementY = ((map0[(y * mapX0 + x)] % 100)) % 10;
				++enemycount;
			}
			//	Finds and Stores Number of Portals
			if ((map0[(y * mapX0 + x)] / 100) == portal) {
				portalinfo[(map0[(y * mapX0 + x)] % 100)].position.x = -1;
				portalinfo[(map0[(y * mapX0 + x)] % 100)].position.y = -1;
				portalinfo[(map0[(y * mapX0 + x)] % 100)].destination.x = -1;
				portalinfo[(map0[(y * mapX0 + x)] % 100)].destination.y = -1;
				portalinfo[(map[(y * mapX + x)] % 100)].cooldown = 0;
				++portalcount;
			}
			//	Finds and Stores Position of All Checkpoints
			if (map0[(y * mapX0 + x)] == checkpoint) {
				checkpointinfo[checkpointcount].x = (x * (float)mapS0) + (float)mapS0 / 2;
				checkpointinfo[checkpointcount].y = (y * (float)mapS0) + (float)mapS0 / 2;
				++checkpointcount;
			}
			//	Finds and Stores Position of Endpoint
			if (map0[(y * mapX0 + x)] == end) {
				endinfo.id += 1;
				endinfo.position.x = (x * (float)mapS0) + (float)mapS0 / 2;
				endinfo.position.y = (y * (float)mapS0) + (float)mapS0 / 2;
				++endcount;
			}
		}
	}

	//	Sets Actual Position of All Portals
	for (int y = 0; y < mapY0; y++) {//		Cycles thru Row
		for (int x = 0; x < mapX0; x++) {//	Cycles thru Column
			if ((map0[(y * mapX0 + x)] / 100) == portal) {
				if (portalinfo[(map0[(y * mapX0 + x)] % 100)].position.x == -1 && portalinfo[(map0[(y * mapX0 + x)] % 100)].position.y == -1) {
					portalinfo[(map0[(y * mapX0 + x)] % 100)].position.x = (x * (float)mapS0) + (float)mapS0 / 2;
					portalinfo[(map0[(y * mapX0 + x)] % 100)].position.y = (y * (float)mapS0) + (float)mapS0 / 2;
				}
				else {
					portalinfo[(map0[(y * mapX0 + x)] % 100)].destination.x = (x * (float)mapS0) + (float)mapS0 / 2;
					portalinfo[(map0[(y * mapX0 + x)] % 100)].destination.y = (y * (float)mapS0) + (float)mapS0 / 2;
				}
			}
		}
	}

	//	Initialises Player Spawn Location
	spawnpos.x = userinfo.position.x;
	spawnpos.y = userinfo.position.y;

}
void Level_Test_Update(void)
{	
	// ---------------------------DRAWING THE MAP--------------------------- //
	//CP_Graphics_ClearBackground(CP_Color_Create(128, 128, 128, 255));
	drawmap_Wall_floor(map0, &mapX0, &mapY0, &mapS0);
	//	Draw Lock
	for (int i = 0; i < gatecount; i++) {
		drawgate(&gateinfo[i].position, &mapS0);
	}
	for (int i = 0; i < gatecount; i++) {
		int ngx = ((int)gateinfo[i].position.x - (mapS0 / 2) )/ mapS0;
		int ngy = ((int)gateinfo[i].position.y - (mapS0 / 2) )/ mapS0;
		if (map0[ngy * mapX0 + ngx] == ground) {
			gatecount = ground;
		}
	}
	//	Draw End
	for (int i = 0; i < endcount; i++) {
		drawgend(&endinfo.position, &mapS0);
	}
	//	Draw Key
	for (int i = 0; i < keycount; i++) {
		drawkeygame(&userinfo.position, &(keyinfo[i]), &mapS0, &playerKeys0);
	}
	if (playerKeys0) drawkeyabove(&userinfo.position, &mapS0);
	//	Draw Portal
	int portalpair = portalcount / 2;
	for (int i = 0; i < portalpair; i++) {
		drawportal(&userinfo.position, &portalinfo[i], 1, mapS0, &(portalinfo[i].cooldown));
	}
	//	Draw Checkpoint
	for (int i = 0; i < checkpointcount; ++i) {
		drawcheckpoint(&checkpointinfo[i], &mapS0);
	}
	cp_collide(&userinfo.position, &spawnpos, mapS0, map0, mapX0);
	//	Draw Enemy
	for (int i = 0; i < enemycount; i++) {
		if (isMenu == FALSE) {
			enemytest(&enemyinfo[i], mapS0, map0, mapX0);
			if (collisionenemy(&userinfo.position, mapS0, &enemyinfo[i]) == 1) {
				player_deathtest(&userinfo.position, &spawnpos, keyinfo, keycount, &playerKeys0);
			};
		}
		else if (isMenu == TRUE) {
			pauseenemy(&enemyinfo[i], mapS);
		}
	}
	//	Draw Player
	if (usercount >= 1) {
		playerGame(&userinfo.position, mapS0, map0, mapX0, &playerKeys0);
	}

	// -----------------------------COMPUTATION----------------------------- //
	levelNexttest(&userinfo.position, mapS0, map0, mapX0);

	// -----------------------------ESCAPE MENU----------------------------- //

	// Escape Menu
	int exit = escape(&isMenu, &userinfo.position);

	// Return to debug menu if Q is pressed
	if (exit == 1)
	{
		reset_game();
		//player_deathtest(&userinfo.position, &spawnpos, keyinfo, keycount, &playerKeys0);
		levelstate = none;
		CP_Engine_SetNextGameState(Level_Menu_Init, Level_Menu_Update, Level_Menu_Exit); // go to game state
	}

}

void Level_Test_Exit(void)
{	
	//	Resets Key Info Array
	for (int i = 0; i < keycount; ++i) {
		keyinfo[i].x = -1000;
		keyinfo[i].y = -1000;
	}
	//	Resets Enemy Info Array
	for (int i = 0; i < enemycount; ++i) {
		enemyinfo[i].x = -1000;
		enemyinfo[i].y = -1000;
	}
	//	Resets Portal Info Array
	for (int i = 0; i < portalcount; ++i) {
		portalinfo[i].position.x = -1000;
		portalinfo[i].position.y = -1000;
		portalinfo[i].destination.x = -1000;
		portalinfo[i].destination.y = -1000;
	}
	//	Resets Count of Assets to 0

	usercount = 0;
	keycount = 0;
	gatecount = 0;
	endcount = 0;
	enemycount = 0;
	checkpointcount = 0;
	portalcount = 0;
	playerkeys = 0;

	CP_Sound_Free(bgTestmusic);
}
