#include "cprocessing.h"
#include "utils.h"
#include "control.h"
#include "enemy.h"
#include "Levels.h"
#include "Levels_Var.h"
#include <stdio.h>
#include <stdlib.h>



CP_Image bg;
int numberstate;
//int mapX = 32, mapY = 18, mapS = 50;
//int map[576] = { 0 };
int tempcount[5] = { 0,0,0,0,0 };
int mapX = 16, mapY = 9, mapS = 100;
int mapSe = 90;
int map[144] = { 0 };



void mapedit(int map[], int *mapX, int *mapY, int *mapS,int *num) {
	int x = 0, y = 0;
	x = (int)CP_Input_GetMouseX() / *mapS;
	y = (int)CP_Input_GetMouseY() / *mapS;

	if (CP_Input_KeyTriggered(KEY_1)) {
		*num = wall;
	}
	if (CP_Input_KeyTriggered(KEY_2)) {
		*num = user;
	}
	if (CP_Input_KeyTriggered(KEY_3)) {
		*num = gate;
	}
	if (CP_Input_KeyTriggered(KEY_4)) {
		*num = key;
	}
	if (CP_Input_KeyTriggered(KEY_5)) {
		*num = enemy;
	}
	if (CP_Input_KeyTriggered(KEY_6)) {
		*num = end;
	}


	if (CP_Input_MouseTriggered(MOUSE_BUTTON_RIGHT) || CP_Input_MouseDragged(MOUSE_BUTTON_RIGHT)) {
		if (map[y * *mapX + x] == end) {
			tempcount[4] = floor;
		}
		if (map[y * *mapX + x] == user) {
			tempcount[0] = floor;
		}
		map[y * *mapX + x] = floor;
	}

	if (*num == 1) {
		if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT) || CP_Input_MouseDragged(MOUSE_BUTTON_LEFT)) {
			if (map[y * *mapX + x] == end) {
				tempcount[4] = floor;
			}
			if (map[y * *mapX + x] == user) {
				tempcount[0] = floor;
			}
			map[y * *mapX + x] = 1;
		}
	}
	if (*num == user) {
		if ((tempcount[0] == 0) && (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT) || CP_Input_MouseDragged(MOUSE_BUTTON_LEFT))) {
			if (map[y * *mapX + x] == 6) {
				tempcount[4] = floor;
			}
			tempcount[0] += 1;
			map[y * *mapX + x] = user;
		}
	}
	if (*num == gate) {
		if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT) || CP_Input_MouseDragged(MOUSE_BUTTON_LEFT)) {
			if (map[y * *mapX + x] == end) {
				tempcount[4] = floor;
			}
			if (map[y * *mapX + x] == user) {
				tempcount[0] = floor;
			}
			map[y * *mapX + x] = 3;
		}
	}
	if (*num == key) {
		if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT) || CP_Input_MouseDragged(MOUSE_BUTTON_LEFT)) {
			if (map[y * *mapX + x] == end) {
				tempcount[4] = floor;
			}
			if (map[y * *mapX + x] == user) {
				tempcount[0] = floor;
			}
			map[y * *mapX + x] = 4;
		}
	}
	if (*num == enemy) {
		if ((CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT) || CP_Input_MouseDragged(MOUSE_BUTTON_LEFT))) {
			if (map[y * *mapX + x] == end) {
				tempcount[4] = floor;
			}
			if (map[y * *mapX + x] == user) {
				tempcount[0] = floor;
			}
			map[y * *mapX + x] = 5;
		}
	}
	if (*num == end) {
		if ((tempcount[4] == 0) && (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT) || CP_Input_MouseDragged(MOUSE_BUTTON_LEFT))) {
			if (map[y * *mapX + x] == user) {
				tempcount[0] = floor;
			}
			tempcount[4] += 1;
			map[y * *mapX + x] = end;
		}
	}


}

void drawmapstroke(int map[], int* mapX, int* mapY, int* mapS) {
	int x, y, xo, yo;
	CP_Color white = CP_Color_Create(255, 255, 255, 255);
	CP_Color grey = CP_Color_Create(125, 125, 125, 255);
	CP_Color blue = CP_Color_Create(0, 100, 255, 255);
	CP_Color yellow = CP_Color_Create(255, 255, 0, 255);
	CP_Color gold = CP_Color_Create(255, 215, 0, 255);
	CP_Color red = CP_Color_Create(255, 50, 0, 255);
	CP_Color green = CP_Color_Create(0, 255, 0, 255);
	CP_Color black = CP_Color_Create(0, 0, 0, 255);


	for (y = 0; y < *mapY; y++) {// check for row
		for (x = 0; x < *mapX; x++) {//check for collum
			switch (map[y * *mapX + x]) {
			case floor:
				CP_Settings_Fill(grey);   //floor
				xo = (x * *mapS);
				yo = (y * *mapS);
				CP_Settings_RectMode(CP_POSITION_CENTER);
				//CP_Settings_NoStroke();
				CP_Graphics_DrawRect(xo + *mapS / 2, yo + *mapS / 2, *mapS, *mapS);
				break;
			case wall:
				CP_Settings_Fill(white);  //wall
				xo = (x * *mapS);
				yo = (y * *mapS);
				CP_Settings_RectMode(CP_POSITION_CENTER);
				//CP_Settings_NoStroke();
				CP_Graphics_DrawRect(xo + *mapS / 2, yo + *mapS / 2, *mapS, *mapS);
				break;
			case user:
				CP_Settings_Fill(blue);   //user
				xo = (x * *mapS);
				yo = (y * *mapS);
				CP_Settings_RectMode(CP_POSITION_CENTER);
				//CP_Settings_NoStroke();
				CP_Graphics_DrawRect(xo + *mapS / 2, yo + *mapS / 2, *mapS, *mapS);

				CP_Settings_TextSize(30.f);
				CP_Settings_Fill(black);
				CP_Font_DrawText("player", xo + *mapS / 2, yo + *mapS / 2);
				break;
			case gate:
				CP_Settings_Fill(gold);   //gate
				xo = (x * *mapS);
				yo = (y * *mapS);
				CP_Settings_RectMode(CP_POSITION_CENTER);
				//CP_Settings_NoStroke();
				CP_Graphics_DrawRect(xo + *mapS / 2, yo + *mapS / 2, *mapS, *mapS);

				CP_Settings_TextSize(30.f);
				CP_Settings_Fill(black);
				CP_Font_DrawText("gate", xo + *mapS / 2, yo + *mapS / 2);
				break;
			case key:
				CP_Settings_Fill(yellow); //key
				xo = (x * *mapS);
				yo = (y * *mapS);
				CP_Settings_RectMode(CP_POSITION_CENTER);
				//CP_Settings_NoStroke();
				CP_Graphics_DrawRect(xo + *mapS / 2, yo + *mapS / 2, *mapS, *mapS);

				CP_Settings_TextSize(30.f);
				CP_Settings_Fill(black);
				CP_Font_DrawText("key", xo + *mapS / 2, yo + *mapS / 2);
				break;
			case enemy:
				CP_Settings_Fill(red);    //enemy
				xo = (x * *mapS);
				yo = (y * *mapS);
				CP_Settings_RectMode(CP_POSITION_CENTER);
				//CP_Settings_NoStroke();
				CP_Graphics_DrawRect(xo + *mapS / 2, yo + *mapS / 2, *mapS, *mapS);

				CP_Settings_TextSize(30.f);
				CP_Settings_Fill(black);
				CP_Font_DrawText("enemy", xo + *mapS / 2, yo + *mapS / 2);
				break;
			case end:
				CP_Settings_Fill(green);  //end
				xo = (x * *mapS);
				yo = (y * *mapS);
				CP_Settings_RectMode(CP_POSITION_CENTER);
				//CP_Settings_NoStroke();
				CP_Graphics_DrawRect(xo + *mapS / 2, yo + *mapS / 2, *mapS, *mapS);

				CP_Settings_TextSize(30.f);
				CP_Settings_Fill(black);
				CP_Font_DrawText("end", xo + *mapS / 2, yo + *mapS / 2);
				break;
			default:
				CP_Settings_Fill(grey);
				xo = (x * *mapS);
				yo = (y * *mapS);
				CP_Settings_RectMode(CP_POSITION_CENTER);
				//CP_Settings_NoStroke();
				CP_Graphics_DrawRect(xo + *mapS / 2, yo + *mapS / 2, *mapS, *mapS);
				break;
			}	
		}
	}
}

void Level_editor_Init(void) {
	int x = 0, y = 0;
	numberstate = wall;
	for (y = 0; y < mapY; y++) {// check for row
		for (x = 0; x < mapX; x++) {//check for collum
			map[y * mapX + x]=wall;
		}
	}
	bg = CP_Image_Load("Assets/graphics/walltexture.png");

}

void Level_editor_Update(void) {
	if (CP_Input_KeyDown(KEY_R)) {
		FILE* mapfile = fopen("Assets/map2.txt", "r");
		fread(map, sizeof(int), MAP_SIZE, mapfile);
		fclose(mapfile);
	}
	CP_Image_Draw(bg, 0.f, 0.f, CP_Image_GetWidth(bg), CP_Image_GetHeight(bg), 255);
	mapedit(map,&mapX, &mapY, &mapSe, &numberstate);
	drawmapstroke(map, &mapX, &mapY, &mapSe);
	if (CP_Input_KeyDown(KEY_S)) {
		FILE* mapfile = fopen("Assets/map3.txt", "w");
		fwrite(map,sizeof(int), MAP_SIZE,mapfile);
		fclose(mapfile);
	}
	if (CP_Input_KeyDown(KEY_Q)) {
			FILE* mapfile = fopen("Assets/map3.txt", "w");
			fwrite(map, sizeof(int), MAP_SIZE, mapfile);
			fclose(mapfile);
			CP_Engine_SetNextGameState(Level_Menu_Init, Level_Menu_Update, Level_Menu_Exit);;
	}
}

void Level_editor_Exit(void) {

}