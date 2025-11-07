#include "cprocessing.h"
#include "utils.h"
#include "control.h"
#include "enemy.h"
#include "Levels.h"
#include "Levels_Var.h"
#include "newmainmenu.h"
#include <stdio.h>
#include <stdlib.h>

//#define Max_entity 100

int map0[MAP_SIZE] = { 0 }; //level specific

int usercount;
int keycount;
int gatecount;
int endcount;
int enemycount;
int cpcount;
int playerKeys0;
float currentElapsedTime ;
static float totalElapsedTime ;

struct obj userinfo, gateinfo[Max_entity], endinfo, cpinfo[Max_entity];
struct Position keyinfo[Max_entity];
struct enemy enemyinfo[Max_entity];

CP_Vector spawnpos;
void Level_Test_Init(void)
{
	FILE* mapfile = fopen("Assets/map11.txt", "r");  //change number beside map for levels
	fread(map0, sizeof(int), MAP_SIZE, mapfile);
	fclose(mapfile);

	usercount = 0;
	keycount = 0;
	gatecount = 0;
	endcount = 0;
	enemycount = 0;
	playerKeys0 = 0;
	cpcount = 0;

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

	cpinfo[cpcount].id = 0;
	cpinfo[cpcount].position.x = -1000;
	cpinfo[cpcount].position.y = 1000;

	enemyinfo[enemycount].x = -1000;
	enemyinfo[enemycount].y = -1000;


	//stores x and y coords of various tile types
	for (int y = 0; y < mapY; y++) {// check for row
		for (int x = 0; x < mapX; x++) {//check for collum
			if (map0[y * mapX + x] == user) {
				userinfo.id += 1;
				userinfo.position.x = (x * mapS) + mapS / 2;
				userinfo.position.y = (y * mapS) + mapS / 2;
				++usercount;
			}
			if (map0[y * mapX + x] == gate) {
				gateinfo[gatecount].id += 1;
				gateinfo[gatecount].position.x = (x * mapS) + mapS / 2;
				gateinfo[gatecount].position.y = (y * mapS) + mapS / 2;
				++gatecount;
			}
			if (map0[y * mapX + x] == key) {
				keyinfo[keycount].x = (x * mapS) + mapS / 2;
				keyinfo[keycount].y = (y * mapS) + mapS / 2;
				keyinfo[keycount].print = 1; //boolean to print
				++keycount;
			}
			if ((map0[y * mapX + x]/100) == enemy) {
				enemyinfo[enemycount].x = (x * mapS) + mapS / 2;
				enemyinfo[enemycount].y = (y * mapS) + mapS / 2;
				enemyinfo[enemycount].movementX = ((map0[y * mapX + x] % 100)) / 10;
				enemyinfo[enemycount].movementY = ((map0[y * mapX + x] % 100)) % 10;
				++enemycount;
			}
			if (map0[y * mapX + x] == end) {
				endinfo.id += 1;
				endinfo.position.x = (x * mapS) + mapS / 2;
				endinfo.position.y = (y * mapS) + mapS / 2;
			}
			if (map0[y * mapX + x] == checkpoint) {
				cpinfo[cpcount].id += 1;
				cpinfo[cpcount].position.x = (x * mapS) + mapS / 2;
				cpinfo[cpcount].position.y = (y * mapS) + mapS / 2;
				++cpcount;
			}
		}
	}



	spawnpos = CP_Vector_Set(userinfo.position.x, userinfo.position.y);

}
void Level_Test_Update(void)
{
	CP_Graphics_ClearBackground(CP_Color_Create(128, 128, 128, 255));
	drawmap(map0, &mapX, &mapY, &mapS);

	for (int i = 0; i < gatecount; i++) {
		drawgate(&gateinfo[i].position, &mapS);
	}
	for (int i = 0; i < gatecount; i++) {
		int ngx = (gateinfo[i].position.x - (mapS / 2)) / mapS;
		int ngy = (gateinfo[i].position.y - (mapS / 2)) / mapS;
		if (map0[ngy * mapX + ngx] == ground) {
			gatecount = 0;
		}
	}
	drawgend(&endinfo.position, &mapS);

	for (int i = 0; i < keycount; i++) {
		drawkeygame(&userinfo.position, &(keyinfo[i]), &mapS, &playerKeys0);
	}

	// Lock
	if (playerKeys0) drawkeyabove(&userinfo.position, &mapS);
	//player
	if (usercount >= 1) {
		playerGame(&userinfo.position, mapS, map0, mapX, &playerKeys0);
	}
	
	//Checkpoint
	levelNext(&userinfo.position, mapS, map0, mapX);

	for (int i = 0; i < enemycount; i++) {
		enemytest(&enemyinfo[i], mapS, map0, mapX);
		if (collisionenemy(&userinfo.position, mapS, &enemyinfo[i]) == 1) {
			player_death(keyinfo, keycount, &playerKeys0);
			userinfo.position = spawnpos;
		};
	}
	//enemyvert(&enemypos, 70.0f, map2, map2X, &dir2);
	//player(&playerpos, map2S, map2, map2X);
	if (collisionenemy(&userinfo.position, mapS, &enemyinfo[0]) == 1) {
		player_death(keyinfo, keycount, &playerKeys0);
		userinfo.position = spawnpos;
	};

	currentElapsedTime = CP_System_GetDt();
	totalElapsedTime = 0;
	totalElapsedTime += currentElapsedTime;
	CP_Font_Set(CP_Font_Load("Assets/BoldPixels.ttf"));
	char buffer[16] = { 0 };
	sprintf_s(buffer, 16, "%.2f", totalElapsedTime);
	CP_Font_DrawText(buffer, 100.0f, 40.0f);

	// Return to debug menu if Q is pressed
	if (CP_Input_KeyDown(KEY_Q))
	{
		reset_game();
		player_death(keyinfo, keycount, &playerKeys0);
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
	currentElapsedTime = 0;
	totalElapsedTime = 0;
}
