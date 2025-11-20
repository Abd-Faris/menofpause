#pragma once
// -----------------------------Gloomy's Escape----------------------------- //
// File:	Level_1.c
// Authors:	[Men of Pause]
// Brief:	This file contains Level 1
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
#include "lose.h"

// Global Variables
extern lives;
BOOL isMenu = FALSE;
CP_Image wasd, showlevel;
CP_Sound bgmusic = NULL;

void Level_1_Init(void)
{
	// ---------LOAD ASSETS------------------------------------------------- //

	// Tutorial Images
	showlevel = CP_Image_Load("Assets/graphics/levels.png");
	wasd = CP_Image_Load("Assets/graphics/wasd.png");
	bgmusic = CP_Sound_LoadMusic("Assets/music/background.wav");
	CP_Sound_PlayMusic(bgmusic);

	// ---------READS MAP FROM FILE----------------------------------------- //
	FILE* mapfile = fopen("Maps/map1.txt", "r");  //change number beside map for levels
	fread(map, sizeof(int), MAX_MAP_SIZE, mapfile);
	fclose(mapfile);


	// ---------INITIALISES VARIABLES--------------------------------------- //
	
	//	Resets Map Scale, Initialises number of tiles in X and Y directions
	mapS = 100;
	mapX = 1600 / mapS;
	mapY = 900 / mapS;

	//	Resets Player Position
	userinfo.id = 0;
	userinfo.position.x = -1000;
	userinfo.position.y = -1000;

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
	for (int y = 0; y < mapY; y++) {//		Cycles thru Row
		for (int x = 0; x < mapX; x++) {//	Cycles thru Column
			//	Finds and Stores Position of Player
			if (map[(y * mapX + x)] == user) {
				userinfo.id += 1;
				userinfo.position.x = (x * (float)mapS) + (float)mapS / 2;
				userinfo.position.y = (y * (float)mapS) + (float)mapS / 2;
				++usercount;
			}
			//	Finds and Stores Position of All gates
			if (map[(y * mapX + x)] == gate) {
				gateinfo[gatecount].id += 1;
				gateinfo[gatecount].position.x = ((float)x * (float)mapS) + (float)mapS / (float)2;
				gateinfo[gatecount].position.y = (y * (float)mapS) + (float)mapS / 2;
				++gatecount;
			}
			//	Finds and Stores Position of All Keys
			if (map[(y * mapX + x)] == key) {
				keyinfo[keycount].x = (x * (float)mapS) + (float)mapS / 2;
				keyinfo[keycount].y = (y * (float)mapS) + (float)mapS / 2;
				keyinfo[keycount].print = 1;
				++keycount;
			}
			//	Finds and Stores Position of All Enemies
			if ((map[(y * mapX + x)] / 100) == enemy) {
				enemyinfo[enemycount].x = (x * mapS) + mapS / 2;
				enemyinfo[enemycount].y = (y * mapS) + mapS / 2;
				enemyinfo[enemycount].movementX = ((map[(y * mapX + x)] % 100)) / 10;
				enemyinfo[enemycount].movementY = ((map[(y * mapX + x)] % 100)) % 10;
				++enemycount;
			}
			//	Finds and Stores Number of Portals
			if ((map[(y * mapX + x)] / 100) == portal) {
				portalinfo[(map[(y * mapX + x)] % 100)].position.x = -1;
				portalinfo[(map[(y * mapX + x)] % 100)].position.y = -1;
				portalinfo[(map[(y * mapX + x)] % 100)].destination.x = -1;
				portalinfo[(map[(y * mapX + x)] % 100)].destination.y = -1;
				portalinfo[(map[(y * mapX + x)] % 100)].cooldown = 0;
				++portalcount;
			}
			//	Finds and Stores Position of All Checkpoints
			if (map[(y * mapX + x)] == checkpoint) {
				checkpointinfo[checkpointcount].x = (x * (float)mapS) + (float)mapS / 2;
				checkpointinfo[checkpointcount].y = (y * (float)mapS) + (float)mapS / 2;
				++checkpointcount;
			}
			//	Finds and Stores Position of Endpoint
			if (map[(y * mapX + x)] == end) {
				endinfo.id += 1;
				endinfo.position.x = (x * (float)mapS) + (float)mapS / 2;
				endinfo.position.y = (y * (float)mapS) + (float)mapS / 2;
				++endcount;
			}
		}
	}

	//	Sets Actual Position of All Portals
	for (int y = 0; y < mapY; y++) {//		Cycles thru Row
		for (int x = 0; x < mapX; x++) {//	Cycles thru Column
			if ((map[(y * mapX + x)] / 100) == portal) {
				if (portalinfo[(map[(y * mapX + x)] % 100)].position.x == -1 && portalinfo[(map[(y * mapX + x)] % 100)].position.y == -1) {
					portalinfo[(map[(y * mapX + x)] % 100)].position.x = (x * (float)mapS) + (float)mapS / 2;
					portalinfo[(map[(y * mapX + x)] % 100)].position.y = (y * (float)mapS) + (float)mapS / 2;
				}
				else {
					portalinfo[(map[(y * mapX + x)] % 100)].destination.x = (x * (float)mapS) + (float)mapS / 2;
					portalinfo[(map[(y * mapX + x)] % 100)].destination.y = (y * (float)mapS) + (float)mapS / 2;
				}
			}
		}
	}

	//	Initialises Player Spawn Location
	spawnpos.x = userinfo.position.x;
	spawnpos.y = userinfo.position.y;

}
void Level_1_Update(void)
{
	// ---------------------------DRAWING THE MAP--------------------------- //

	//	Draw Map
	drawmap_Wall_floor(map, &mapX, &mapY, &mapS);
	//	Draw Lock
	for (int i = 0; i < gatecount; i++) {
		drawgate(&gateinfo[i].position, &mapS);
	}
	for (int i = 0; i < gatecount; i++) {
		int ngx = ((int)gateinfo[i].position.x - (mapS / 2)) / mapS;
		int ngy = ((int)gateinfo[i].position.y - (mapS / 2)) / mapS;
		if (map[ngy * mapX + ngx] == ground) {
			gatecount = ground;
		}
	}
	//	Draw End
	for (int i = 0; i < endcount; i++) {
		drawgend(&endinfo.position, &mapS);
	}
	//	Draw Key
	for (int i = 0; i < keycount; i++) {
		drawkeygame(&userinfo.position, &(keyinfo[i]), &mapS, &playerkeys);
	}
	if (playerkeys) drawkeyabove(&userinfo.position, &mapS);
	//	Draw Portal
	int portalpair = portalcount / 2;
	for (int i = 0; i < portalpair; i++) {
		drawportal(&userinfo.position, &portalinfo[i], 1, mapS, &(portalinfo[i].cooldown));
	}
	//	Draw Checkpoint
	for (int i = 0; i < checkpointcount; ++i) {
		drawcheckpoint(&checkpointinfo[i], &mapS);
	}
	cp_collide(&userinfo.position, &spawnpos, mapS, map, mapX);

	//	Draw Enemy
	for (int i = 0; i < enemycount; i++) {
		enemytest(&enemyinfo[i], mapS, map, mapX);
		if (collisionenemy(&userinfo.position, mapS, &enemyinfo[i]) == 1) {
			player_deathtest(&userinfo.position, &spawnpos, keyinfo, keycount, &playerkeys);
		};
	}
	//	Draw Player
	if (usercount >= 1) {
		if (isMenu == FALSE) {
			playerGame(&userinfo.position, mapS, map, mapX, &playerkeys);
		}
	}

	// ---------------------------DRAW TUTORIAL TEXTS------------------------ //

	CP_Image_Draw(wasd, 200, 700, 120, 120, 255); 
	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("W", 200, 700);
	CP_Font_DrawText("UP", 200, 720);

	CP_Image_Draw(wasd, 200, 820, 120, 120, 255); 
	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("S", 200, 820);
	CP_Font_DrawText("DOWN", 200, 840);

	CP_Image_Draw(wasd, 80, 820, 120, 120, 255); 
	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("A", 80, 820);
	CP_Font_DrawText("LEFT", 80, 840);

	CP_Image_Draw(wasd, 320, 820, 120, 120, 255); 
	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("D", 320, 820);
	CP_Font_DrawText("RIGHT", 320, 840);

	CP_Settings_Fill(CP_Color_Create(255, 255, 255, 255));
	CP_Font_DrawTextBox("GET KEY!", 900, 250, 100);

	CP_Settings_Fill(CP_Color_Create(255, 255, 255, 255));
	CP_Font_DrawText("UNLOCK!", 1360, 380);

	CP_Settings_Fill(CP_Color_Create(255, 255, 255, 255));
	CP_Font_DrawTextBox("END HERE!", 1500, 440, 100);

	CP_Image_Draw(showlevel, 1500, 860, 150, 60, 255);
	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("LEVEL 1", 1500, 865);


	// -----------------------------COMPUTATION----------------------------- //

	//	Detect Player-Endpoint Collision to trigger next level
	levelNext(&userinfo.position, mapS, map, mapX);
	timer();		// Updates and Displays Timer
	death_count();	// Updates and Displays Death Count

	// -----------------------------ESCAPE MENU----------------------------- //

	// Escape Menu
	int exit = escape(&isMenu, &userinfo.position);

	if (exit == 1) {
		reset_game();
		playerkeys = 0;
		CP_Engine_SetNextGameState(giveup_Init, giveup_Update, giveup_Exit);
	}
	if (lives == 0) {
		CP_Engine_SetNextGameState(lose_Init, lose_Update, lose_Exit);
	}
	
	// Return to debug menu if Q is pressed
	//if (CP_Input_KeyDown(KEY_Q))
	//{
	//		reset_game();
	//		//CP_Engine_SetNextGameState(Level_Menu_Init, Level_Menu_Update, Level_Menu_Exit); // go to game state
	//		 CP_Engine_SetNextGameState(giveup_Init, giveup_Update, giveup_Exit);
	//		 
	//	}
		/*else {
			CP_Engine_SetNextGameState(Level_Menu_Init, Level_Menu_Update, Level_Menu_Exit);
			quit = 0;
		}
		
	}*/

}

void Level_1_Exit(void)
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
}
