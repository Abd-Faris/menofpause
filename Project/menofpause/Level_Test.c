#include "cprocessing.h"
#include "utils.h"
#include "control.h"
#include "enemy.h"
#include "Levels.h"
#include "Levels_Var.h"
#include "newmainmenu.h"
#include <stdio.h>
#include <stdlib.h>

#define Max_entity 100
int map0[MAP_SIZE] = { 0 };

struct obj {
	int id;
	CP_Vector position;
};

int dir0 = 0;
int usercount = 0;
int keycount = 0;
int gatecount = 0;
int endcount = 0;
int enemycount = 0;
int playerKeys0 = 0;

struct obj user, gate[Max_entity], end, enemy[Max_entity];
struct Position key[Max_entity];

CP_Vector playerpos, keypos, gatepos, enemypos, endpos;
void Level_Test_Init(void)
{
	FILE* mapfile = fopen("Assets/map1.txt", "r");  
	fread(map0, sizeof(int), MAP_SIZE, mapfile);
	fclose(mapfile);

	user.id = 0;
	user.position.x = -1000;
	user.position.y = -1000;
	playerKeys0 = 0;

	key[keycount].x = -1000;
	key[keycount].y = -1000;

	gate[gatecount].id = 0;
	gate[gatecount].position.x = -1000;
	gate[gatecount].position.y = -1000;

	end.id = 0;
	end.position.x = -1000;
	end.position.y = 1000;

	enemy[enemycount].id = 0;
	enemy[enemycount].position.x = -1000;
	enemy[enemycount].position.y = -1000;



	for (int y = 0; y < mapY; y++) {// check for row
		for (int x = 0; x < mapX; x++) {//check for collum
			if (map0[y * mapX + x] == 2) {
				user.id += 1;
				user.position.x = (x * mapS) + mapS / 2;
				user.position.y = (y * mapS) + mapS / 2;
			}
			if (map0[y * mapX + x] == 3) {
				gate[gatecount].id += 1;
				gate[gatecount].position.x = (x * mapS) + mapS / 2;
				gate[gatecount].position.y = (y * mapS) + mapS / 2;
				++gatecount;
			}
			if (map0[y * mapX + x] == 4) {
				key[keycount].x = (x * mapS) + mapS / 2;
				key[keycount].y = (y * mapS) + mapS / 2;
				key[keycount].print = 1;
				++keycount;
			}
			if (map0[y * mapX + x] == 5) {
				enemy[enemycount].id = enemycount;
				enemy[enemycount].position.x = (x * mapS) + mapS / 2;
				enemy[enemycount].position.y = (y * mapS) + mapS / 2;
				++enemycount;
			}
			if (map0[y * mapX + x] == 6) {
				end.id += 1;
				end.position.x = (x * mapS) + mapS / 2;
				end.position.y = (y * mapS) + mapS / 2;
			}
		}
	}



	endpos = CP_Vector_Set(end.position.x, end.position.y);

}
void Level_Test_Update(void)
{
	CP_Graphics_ClearBackground(CP_Color_Create(128, 128, 128, 255));
	drawmap(map0, &mapX, &mapY, &mapS);

	for (int i = 0; i < gatecount; i++) {
		drawgate(&gate[i].position,&mapS);
	}
	for (int i = 0; i < gatecount; i++) {
		int ngx = (gate[i].position.x - (mapS / 2)) / mapS;
		int ngy = (gate[i].position.y - (mapS / 2)) / mapS;
		if (map0[ngy * mapX + ngx] == 0) {
			gatecount = 0;
		}
	}
	drawgend(&endpos,&mapS);

	for (int i = 0; i < enemycount; i++) {
		enemyvert(&enemy[i].position, 70, map0, mapX, &dir0);
	}

	for (int i = 0; i < keycount; i++) {
		drawkeygame(&user.position, &(key[i]), &mapS, &playerKeys0);
	}
	
	// Lock
	if (playerKeys0) drawkeyabove(&user.position, &mapS);
	//player
	playerGame(&user.position, mapS, map0, mapX, &playerKeys0);
	//Checkpoint
	levelNext(&user.position, mapS, map0, mapX);

	// Return to debug menu if Q is pressed
	if (CP_Input_KeyDown(KEY_Q))
	{
		reset_game();
		player_death(key, keycount, &playerKeys0);
		CP_Engine_SetNextGameState(Level_Menu_Init, Level_Menu_Update, Level_Menu_Exit); // go to game state
	}
	
	
}

void Level_Test_Exit(void)
{
	for (int i = 0; i < keycount; ++i) {
		key[keycount].x = -1000;
		key[keycount].y = -1000;
	}
	for (int i = 0; i < enemycount; ++i) {
		enemy[i].id = 0;
		enemy[i].position.x = -1000;
		enemy[i].position.y = -1000;
	}
}
