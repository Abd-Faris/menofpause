#include "cprocessing.h"
#include "control.h"
#include "enemy.h"
#include "Levels.h"
#include "Levels_Var.h"
#include "newmainmenu.h"
#include <stdio.h>
#include <stdlib.h>

int map0[MAX_MAP_SIZE] = { 0 };
int mapS0, mapX0, mapY0;


int cooldown0;
int playerKeys0;

float currentElapsedTime;
static float totalElapsedTime;

struct obj userinfo, gateinfo[Max_entity], endinfo;
struct Position keyinfo[Max_entity],checkpointinfo[Max_entity],spawnpos;
struct Portal portalinfo[Max_entity];
struct enemy enemyinfo[Max_entity];

void Level_Test_Init(void)
{
	FILE* mapfile = fopen(mapfilename, "r");  //change number beside map for levels
	fread(map0, sizeof(int), MAX_MAP_SIZE, mapfile);
	fclose(mapfile);

	mapS0 = 100;
	mapX0 = 1600 / mapS0;
	mapY0 = 900 / mapS0;

	userinfo.id = 0;
	userinfo.position.x = -1000;
	userinfo.position.y = -1000;
	playerKeys0 = 0;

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

	for (int y = 0; y < mapY0; y++) {// check for row
		for (int x = 0; x < mapX0; x++) {//check for collum
			if (map0[(y * mapX0 + x)] == user) {
				userinfo.id += 1;
				userinfo.position.x = (x * (float)mapS0) + (float)mapS0 / 2;
				userinfo.position.y = (y * (float)mapS0) + (float)mapS0 / 2;
				++usercount;
			}
			if (map0[(y * mapX0 + x)] == gate) {
				gateinfo[gatecount].id += 1;
				gateinfo[gatecount].position.x = (x * (float)mapS0) + (float)mapS0 / 2;
				gateinfo[gatecount].position.y = (y * (float)mapS0) + (float)mapS0 / 2;
				++gatecount;
			}
			if (map0[(y * mapX0 + x)] == key) {
				keyinfo[keycount].x = (x * (float)mapS0) + (float)mapS0 / 2;
				keyinfo[keycount].y = (y * (float)mapS0) + (float)mapS0 / 2;
				keyinfo[keycount].print = 1;
				++keycount;
			}
			if ((map0[(y * mapX0 + x)]/100) == enemy) {
				enemyinfo[enemycount].x = (x * mapS0) + mapS0 / 2;
				enemyinfo[enemycount].y = (y * mapS0) + mapS0 / 2;
				enemyinfo[enemycount].movementX = ((map0[(y * mapX0 + x)] % 100)) / 10;
				enemyinfo[enemycount].movementY = ((map0[(y * mapX0 + x)] % 100)) % 10;
				++enemycount;
			}
			
			if ((map0[(y * mapX0 + x)] / 100) == portal) {
				portalinfo[(map0[(y * mapX0 + x)] % 100)].position.x = -1;
				portalinfo[(map0[(y * mapX0 + x)] % 100)].position.y = -1;
				portalinfo[(map0[(y * mapX0 + x)] % 100)].destination.x = -1;
				portalinfo[(map0[(y * mapX0 + x)] % 100)].destination.y = -1;
				portalinfo[(map[(y * mapX + x)] % 100)].cooldown = 0;
				++portalcount;
			}

			if (map0[(y * mapX0 + x)] == checkpoint) {
				checkpointinfo[checkpointcount].x = (x * (float)mapS0) + (float)mapS0 / 2;
				checkpointinfo[checkpointcount].y = (y * (float)mapS0) + (float)mapS0 / 2;
				++checkpointcount;
			}
			if (map0[(y * mapX0 + x)] == end) {
				endinfo.id += 1;
				endinfo.position.x = (x * (float)mapS0) + (float)mapS0 / 2;
				endinfo.position.y = (y * (float)mapS0) + (float)mapS0 / 2;
				++endcount;
			}
		}
	}

	for (int y = 0; y < mapY0; y++) {
		for (int x = 0; x < mapX0; x++) {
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


	spawnpos.x = userinfo.position.x;
	spawnpos.y = userinfo.position.y;

}
void Level_Test_Update(void)
{
	CP_Graphics_ClearBackground(CP_Color_Create(128, 128, 128, 255));
	drawmap_Wall_floor(map0, &mapX0, &mapY0, &mapS0);
	// Lock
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
	//end
	for (int i = 0; i < endcount; i++) {
		drawgend(&endinfo.position, &mapS0);
	}
	//key
	for (int i = 0; i < keycount; i++) {
		drawkeygame(&userinfo.position, &(keyinfo[i]), &mapS0, &playerKeys0);
	}
	if (playerKeys0) drawkeyabove(&userinfo.position, &mapS0);
	// portal
	int portalpair = portalcount / 2;
	for (int i = 0; i < portalpair; i++) {
		drawportal(&userinfo.position, &portalinfo[i], 1, mapS0, &(portalinfo[i].cooldown));
	}
	//Checkpoint
	for (int i = 0; i < checkpointcount; ++i) {
		drawcheckpoint(&checkpointinfo[i], &mapS0);
	}
	cp_collide(&userinfo.position, &spawnpos, mapS0, map0, mapX0);
	
	//enemy
	for (int i = 0; i < enemycount; i++) {
		enemytest(&enemyinfo[i], mapS0, map0, mapX0);
		if (collisionenemy(&userinfo.position, mapS0, &enemyinfo[i]) == 1) {
			player_deathtest(&userinfo.position,&spawnpos, keyinfo, keycount, &playerKeys0);
		};
	}
	//player
	if (usercount >= 1) {
		playerGame(&userinfo.position, mapS0, map0, mapX0, &playerKeys0);
		//Checkpoint
	}
	levelNexttest(&userinfo.position, mapS0, map0, mapX0);

	// Return to debug menu if Q is pressed
	if (CP_Input_KeyDown(KEY_Q))
	{
		reset_game();
		//player_deathtest(&userinfo.position, &spawnpos, keyinfo, keycount, &playerKeys0);
		levelstate = none;
		CP_Engine_SetNextGameState(Level_Menu_Init, Level_Menu_Update, Level_Menu_Exit); // go to game state
	}

}

void Level_Test_Exit(void)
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
