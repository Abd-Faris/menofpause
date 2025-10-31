#include "cprocessing.h"
#include "utils.h"
#include "control.h"
#include "enemy.h"
#include "Levels.h"
#include "Levels_Var.h"
#include <stdio.h>
#include <stdlib.h>

int playerVar[] = { 0,-100,-100 };
int gateVar[] = { 0,-100,-100 };
int keyVar[] = { 0,-100,-100 };
int endVar[] = { 0,-100,-100 };
int numberstate;
//int mapX = 32, mapY = 18, mapS = 50;
//int map[576] = { 0 };
int mapX = 16, mapY = 9, mapS = 100;
int map[144] = { 0 };


void mapedit(int map[],int playerVar[], int gateVar[], int keyVar[], int endVar[], int *mapX, int *mapY, int *mapS,int *num) {
	int x = 0, y = 0;
	x = (int)CP_Input_GetMouseX() / *mapS;
	y = (int)CP_Input_GetMouseY() / *mapS;

	if (CP_Input_KeyTriggered(KEY_1)) {
		*num = 1;
	}
	if (CP_Input_KeyTriggered(KEY_2)) {
		*num = 2;
	}
	if (CP_Input_KeyTriggered(KEY_3)) {
		*num = 3;
	}
	if (CP_Input_KeyTriggered(KEY_4)) {
		*num = 4;
	}
	if (CP_Input_KeyTriggered(KEY_5)) {
		*num = 5;
	}


	if (CP_Input_MouseTriggered(MOUSE_BUTTON_RIGHT) || CP_Input_MouseDragged(MOUSE_BUTTON_RIGHT)) {
		if (map[y * *mapX + x] == 5) {
			endVar[0] = 0;
		}
		if (map[y * *mapX + x] == 2) {
			playerVar[0] = 0;
		}
		map[y * *mapX + x] = 0;
	}

	if (*num == 1) {
		if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT) || CP_Input_MouseDragged(MOUSE_BUTTON_LEFT)) {
			if (map[y * *mapX + x] == 5) {
				endVar[0] = 0;
			}
			if (map[y * *mapX + x] == 2) {
				playerVar[0] = 0;
			}
			map[y * *mapX + x] = 1;
		}
	}
	if (*num == 2) {
		if ((playerVar[0] == 0) && (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT) || CP_Input_MouseDragged(MOUSE_BUTTON_LEFT))) {
			if (map[y * *mapX + x] == 5) {
				endVar[0] = 0;
			}
			playerVar[0] += 1;
			map[y * *mapX + x] = 2;
		}
	}
	if (*num == 3) {
		if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT) || CP_Input_MouseDragged(MOUSE_BUTTON_LEFT)) {
			if (map[y * *mapX + x] == 5) {
				endVar[0] = 0;
			}
			if (map[y * *mapX + x] == 2) {
				playerVar[0] = 0;
			}
			map[y * *mapX + x] = 3;
		}
	}
	if (*num == 4) {
		if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT) || CP_Input_MouseDragged(MOUSE_BUTTON_LEFT)) {
			if (map[y * *mapX + x] == 5) {
				endVar[0] = 0;
			}
			if (map[y * *mapX + x] == 2) {
				playerVar[0] = 0;
			}
			map[y * *mapX + x] = 4;
		}
	}
	if (*num == 5) {
		if ((endVar[0] == 0) && (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT) || CP_Input_MouseDragged(MOUSE_BUTTON_LEFT))) {
			if (map[y * *mapX + x] == 2) {
				playerVar[0] = 0;
			}
			endVar[0] += 1;
			map[y * *mapX + x] = 5;
		}
	}

	for (int y = 0; y < *mapY; y++) {// check for row
		for (int x = 0; x < *mapX; x++) {
			if (map[y * *mapX + x] != 2) {
				playerVar[1] = -100;
				playerVar[2] = -100;
			}
			if (map[y * *mapX + x] != 3) {
				gateVar[1] = -100;
				gateVar[2] = -100;
			}
			if (map[y * *mapX + x] != 4) {
				keyVar[1] = -100;
				keyVar[2] = -100;
			}
			if (map[y * *mapX + x] != 5) {
				endVar[1] = -100;
				endVar[2] = -100;
			}
		}
	}
}

void drawmapstroke(int map[], int* mapX, int* mapY, int* mapS) {
	int x, y, xo, yo;
	CP_Color white = CP_Color_Create(255, 255, 255, 255);
	CP_Color grey = CP_Color_Create(125, 125, 125, 255);
	CP_Color blue = CP_Color_Create(0, 0, 255, 255);
	CP_Color yellow = CP_Color_Create(255, 255, 0, 255);
	CP_Color red = CP_Color_Create(255, 0, 0, 255);
	CP_Color green = CP_Color_Create(0, 255, 0, 255);



	for (y = 0; y < *mapY; y++) {// check for row
		for (x = 0; x < *mapX; x++) {//check for collum
			switch (map[y * *mapX + x]) {
			case 0:
				CP_Settings_Fill(grey);
				break;
			case 1:
				CP_Settings_Fill(white);
				break;
			case 2:
				CP_Settings_Fill(blue);
				break;
			case 3:
				CP_Settings_Fill(red);
				break;
			case 4:
				CP_Settings_Fill(yellow);
				break;
			case 5:
				CP_Settings_Fill(green);
				break;
			default:
				CP_Settings_Fill(grey);
				break;
			}
			xo = (x * *mapS);
			yo = (y * *mapS);
			CP_Settings_RectMode(CP_POSITION_CENTER);
			//CP_Settings_NoStroke();
			CP_Graphics_DrawRect(xo + *mapS / 2, yo + *mapS / 2, *mapS, *mapS);
		}
	}
}

void Level_editor_Init(void) {
	int x = 0, y = 0;
	numberstate = 1;
}

void Level_editor_Update(void) {
	CP_Graphics_ClearBackground(CP_Color_Create(200, 200, 240, 255));
	mapedit(map, playerVar,gateVar, keyVar,endVar, &mapX, &mapY, &mapS, &numberstate);
	drawmapstroke(map, &mapX, &mapY, &mapS);
	FILE* mapfile = fopen("map.txt", "w");
	if (CP_Input_KeyDown(KEY_S)) {
		fwrite(map,sizeof(int),144,map);
		fclose(mapfile);
	}
	if (CP_Input_KeyDown(KEY_Q)) CP_Engine_SetNextGameState(Level_Menu_Init, Level_Menu_Update, Level_Menu_Exit);; // go to game state
}

void Level_editor_Exit(void) {

}