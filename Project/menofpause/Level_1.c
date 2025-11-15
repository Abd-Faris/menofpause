#pragma once
#include "cprocessing.h"
#include "utils.h"
#include "control.h"
#include "enemy.h"
#include "Levels.h"
#include "Levels_Var.h"
#include "newmainmenu.h"
#include <stdio.h>
#include <stdlib.h>
#include "lose.h"

extern lives;
float currentElapsedTime;
static float totalElapsedTime;

BOOL isMenu = FALSE;

struct obj userinfo, gateinfo[Max_entity], endinfo;
struct Position keyinfo[Max_entity], checkpointinfo[Max_entity];
struct Portal portalinfo[Max_entity];
struct enemy enemyinfo[Max_entity];

CP_Vector spawnpos;
void Level_1_Init(void)
{
	FILE* mapfile = fopen("Maps/map1.txt", "r");  //change number beside map for levels
	fread(map, sizeof(int), MAX_MAP_SIZE, mapfile);
	fclose(mapfile);

	mapS = 100;
	mapX = 1600 / mapS;
	mapY = 900 / mapS;

	userinfo.id = 0;
	userinfo.position.x = -1000;
	userinfo.position.y = -1000;

	keyinfo[keycount].x = -1000;
	keyinfo[keycount].y = -1000;

	gateinfo[gatecount].id = 0;
	gateinfo[gatecount].position.x = -1000;
	gateinfo[gatecount].position.y = -1000;


	endinfo.id = 0;
	endinfo.position.x = -1000;
	endinfo.position.y = 1000;

	enemyinfo[enemycount].x = -1000;
	enemyinfo[enemycount].y = -1000;

	for (int y = 0; y < mapY; y++) {// check for row
		for (int x = 0; x < mapX; x++) {//check for collum
			if (map[(y * mapX + x)] == user) {
				userinfo.id += 1;
				userinfo.position.x = (x * mapS) + mapS / 2;
				userinfo.position.y = (y * mapS) + mapS / 2;
				++usercount;
			}
			if (map[(y * mapX + x)] == gate) {
				gateinfo[gatecount].id += 1;
				gateinfo[gatecount].position.x = (x * mapS) + mapS / 2;
				gateinfo[gatecount].position.y = (y * mapS) + mapS / 2;
				++gatecount;
			}
			if (map[(y * mapX + x)] == key) {
				keyinfo[keycount].x = (x * mapS) + mapS / 2;
				keyinfo[keycount].y = (y * mapS) + mapS / 2;
				keyinfo[keycount].print = 1;
				++keycount;
			}
			if ((map[(y * mapX + x)] / 100) == enemy) {
				enemyinfo[enemycount].x = (x * mapS) + mapS / 2;
				enemyinfo[enemycount].y = (y * mapS) + mapS / 2;
				enemyinfo[enemycount].movementX = ((map[(y * mapX + x)] % 100)) / 10;
				enemyinfo[enemycount].movementY = ((map[(y * mapX + x)] % 100)) % 10;
				++enemycount;
			}

			if ((map[(y * mapX + x)] / 100) == portal) {
				portalinfo[(map[(y * mapX + x)] % 100)].position.x = -1;
				portalinfo[(map[(y * mapX + x)] % 100)].position.y = -1;
				portalinfo[(map[(y * mapX + x)] % 100)].destination.x = -1;
				portalinfo[(map[(y * mapX + x)] % 100)].destination.y = -1;
				portalinfo[(map[(y * mapX + x)] % 100)].cooldown = 0;
				++portalcount;
			}

			if (map[(y * mapX + x)] == checkpoint) {
				checkpointinfo[checkpointcount].x = (x * mapS) + mapS / 2;
				checkpointinfo[checkpointcount].y = (y * mapS) + mapS / 2;
				++checkpointcount;
			}
			if (map[(y * mapX + x)] == end) {
				endinfo.id += 1;
				endinfo.position.x = (x * mapS) + mapS / 2;
				endinfo.position.y = (y * mapS) + mapS / 2;
				++endcount;
			}
		}
	}

	for (int y = 0; y < mapY; y++) {// check for row
		for (int x = 0; x < mapX; x++) {//check for collum
			if ((map[(y * mapX + x)] / 100) == portal) {
				if (portalinfo[(map[(y * mapX + x)] % 100)].position.x == -1 && portalinfo[(map[(y * mapX + x)] % 100)].position.y == -1) {
					portalinfo[(map[(y * mapX + x)] % 100)].position.x = (x * mapS) + mapS / 2;
					portalinfo[(map[(y * mapX + x)] % 100)].position.y = (y * mapS) + mapS / 2;
				}
				else {
					portalinfo[(map[(y * mapX + x)] % 100)].destination.x = (x * mapS) + mapS / 2;
					portalinfo[(map[(y * mapX + x)] % 100)].destination.y = (y * mapS) + mapS / 2;
				}
			}
		}
	}


	spawnpos = CP_Vector_Set(userinfo.position.x, userinfo.position.y);

}
void Level_1_Update(void)
{
	CP_Graphics_ClearBackground(CP_Color_Create(128, 128, 128, 255));
	drawmap_Wall_floor(map, &mapX, &mapY, &mapS);
	// Lock
	for (int i = 0; i < gatecount; i++) {
		drawgate(&gateinfo[i].position, &mapS);
	}
	for (int i = 0; i < gatecount; i++) {
		int ngx = (gateinfo[i].position.x - (mapS / 2)) / mapS;
		int ngy = (gateinfo[i].position.y - (mapS / 2)) / mapS;
		if (map[ngy * mapX + ngx] == ground) {
			gatecount = ground;
		}
	}
	//end
	for (int i = 0; i < endcount; i++) {
		drawgend(&endinfo.position, &mapS);
	}
	//key
	for (int i = 0; i < keycount; i++) {
		drawkeygame(&userinfo.position, &(keyinfo[i]), &mapS, &playerkeys);
	}
	if (playerkeys) drawkeyabove(&userinfo.position, &mapS);
	// portal
	int portalpair = portalcount / 2;
	for (int i = 0; i < portalpair; i++) {
		drawportal(&userinfo.position, &portalinfo[i], 1, mapS, &(portalinfo[i].cooldown));
	}
	//Checkpoint
	for (int i = 0; i < checkpointcount; ++i) {
		drawcheckpoint(&checkpointinfo[i], &mapS);
	}
	cp_collide(&userinfo.position, &spawnpos, mapS, map, mapX);

	//enemy
	for (int i = 0; i < enemycount; i++) {
		enemytest(&enemyinfo[i], mapS, map, mapX);
		if (collisionenemy(&userinfo.position, mapS, &enemyinfo[i]) == 1) {
			player_deathtest(&userinfo.position, &spawnpos, keyinfo, keycount, &playerkeys);
		};
	}
	//player
	if (usercount >= 1) {
		if (isMenu == FALSE) {
			playerGame(&userinfo.position, mapS, map, mapX, &playerkeys);
		}
		//Checkpoint
	}
	levelNext(&userinfo.position, mapS, map, mapX);

	timer();
	death_count();

	int exit = escape(&isMenu, &userinfo.position);

	if (exit == 1) {
		reset_game();
		playerkeys = 0;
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
		/*else {
			CP_Engine_SetNextGameState(Level_Menu_Init, Level_Menu_Update, Level_Menu_Exit);
			quit = 0;
		}
		
	}*/

}

void Level_1_Exit(void)
{
	for (int i = 0; i < keycount; ++i) {
		keyinfo[i].x = -1000;
		keyinfo[i].y = -1000;
	}
	for (int i = 0; i < enemycount; ++i) {
		enemyinfo[i].x = -1000;
		enemyinfo[i].y = -1000;
	}
	for (int i = 0; i < portalcount; ++i) {
		portalinfo[i].position.x = -1000;
		portalinfo[i].position.y = -1000;
		portalinfo[i].destination.x = -1000;
		portalinfo[i].destination.y = -1000;
	}
	currentElapsedTime = 0;
	totalElapsedTime = 0;

	usercount = 0;
	keycount = 0;
	gatecount = 0;
	endcount = 0;
	enemycount = 0;
	checkpointcount = 0;
	portalcount = 0;
	playerkeys = 0;
}
