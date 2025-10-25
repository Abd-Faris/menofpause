#include "cprocessing.h"
#include "utils.h"
#include "mainmenu.h"
#include "control.h"
#include "enemy.h"
#include "newmainmenu.h"


float px = 150, py = 150;
CP_Vector playerpos, enemypos;
int mapX = 16, mapY = 9, mapS = 100;
int map[] =
{
	1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
	1,0,0,1,0,0,0,0,0,0,0,0,0,0,0,1,
	1,0,0,1,0,1,1,1,1,0,0,0,0,0,0,1,
	1,0,0,1,0,0,0,0,1,0,0,0,0,1,1,1,
	1,0,0,1,0,0,0,0,1,0,0,0,0,0,0,1,
	1,0,0,1,0,1,0,0,0,0,0,0,0,1,1,1,
	1,0,0,0,0,1,0,0,0,0,0,0,0,0,0,1,
	1,0,0,0,0,1,0,0,0,0,0,0,0,0,0,1,
	1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,

};

void drawmap(int map[], int mapX, int mapY, int mapS) {
	int x, y, xo, yo;
	CP_Color white = CP_Color_Create(255, 255, 255, 255);
	CP_Color grey = CP_Color_Create(125, 125, 125, 255);
	CP_Color green = CP_Color_Create(0, 255, 0, 255);
	CP_Color red = CP_Color_Create(255, 0, 0, 255);
	CP_Color yellow = CP_Color_Create(255, 255, 0, 255);

	for (y = 0; y < mapY; y++) {// check for row
		for (x = 0; x < mapX; x++) {//check for collum
			switch (map[y * mapX + x]) {
			case 1:
				CP_Settings_Fill(white);
				break;
			default:
				CP_Settings_Fill(grey);
				break;
			}
			xo = (x * mapS); 
			yo = (y * mapS);
			CP_Settings_RectMode(CP_POSITION_CENTER);
			CP_Settings_NoStroke();
			CP_Graphics_DrawRect(xo+mapS/2, yo+ mapS / 2, mapS, mapS);
		}
	}
}

/*void drawplayer(float px, float py) {
    CP_Color blue = CP_Color_Create(0, 0, 255, 255);

    CP_Settings_Fill(blue);
	CP_Settings_RectMode(CP_POSITION_CENTER);
    CP_Graphics_DrawRect(px, py, 70.0f, 70.0f);

}*/

void drawkey(void) {
	CP_Color yellow = CP_Color_Create(255, 255, 0, 255);

	CP_Settings_Fill(yellow);
	CP_Settings_RectMode(CP_POSITION_CENTER);
	CP_Graphics_DrawRect(750, 350, 50.0f, 50.0f);
}

void drawgate(void) {
	CP_Color red = CP_Color_Create(255, 0, 0, 255);

	CP_Settings_Fill(red);
	CP_Settings_RectMode(CP_POSITION_CENTER);
	CP_Graphics_DrawRect(1350, 450, 25.0f, 100.0f);
}
/*
int colission(void){
	int mx, my, mp, mx_oP, my_oP, mx_oN, my_oN, offset;// this stuff checks if there is a tile that is white or black and resets it to starting position
	mx = px / 100;
	my = py / 100;
	offset = 30;// offset is slightly more than half the palyer length
	mx_oP = (px + offset) / 100;
	my_oP = (py + offset) / 100;
	mx_oN = (px - offset) / 100;
	my_oN = (py - offset) / 100;

	if (map[my * mapX + mx_oP] != 1 || map[my * mapX + mx_oN] != 1 || map[my_oP * mapX + mx] != 1 || map[my_oN * mapX + mx] != 1) {
		return 1;
	}

	if (map[my * mapX + mx_oP] == 2 || map[my * mapX + mx_oN] == 2 || map[my_oP * mapX + mx] == 2 || map[my_oN * mapX + mx] == 2) {
		return 2;
	}
}
*/

/*void keypress(float x, float y, int map[], int mapX) {
	int speed = 300;
	int mx, my, mp, mx_oP, my_oP, mx_oN, my_oN, offset;// this stuff checks if there is a tile that is white or black and resets it to starting position
	mx = px / 100;
	my = py / 100;
	offset = 40;// offset is slightly more than half the palyer length
	mx_oP = (px + offset) / 100;
	my_oP = (py + offset) / 100;
	mx_oN = (px - offset) / 100;
	my_oN = (py - offset) / 100;

	if (CP_Input_KeyDown(KEY_D)) {

		if (map[my * mapX + mx_oP] == 0) {
			px += speed * CP_System_GetDt();
		}
		
	}

	if (CP_Input_KeyDown(KEY_A)) {
		
		if (map[my * mapX + mx_oN] == 0) {
			px -= speed * CP_System_GetDt();
		}
	}

	if (CP_Input_KeyDown(KEY_S)) {

		if (map[my_oP * mapX + mx] == 0) {
			py += speed * CP_System_GetDt();
			
		}
	}

	if (CP_Input_KeyDown(KEY_W)) {
	

		if (map[my_oN * mapX + mx] == 0) {
			py -= speed * CP_System_GetDt();
		}
	}
}*/
int dir = 0;
void GameDriver_Init(void)
{
	playerpos = CP_Vector_Set(150, 150);

	enemypos = CP_Vector_Set(1000, 150);

	
}


void GameDriver_Update(void)
{
	CP_Graphics_ClearBackground(CP_Color_Create(128, 128, 128, 255));
	//keypress(px, py, map, mapX);
	drawmap(map, mapX, mapY, mapS);
	drawkey();
	drawgate();
	enemyvert(&enemypos, 70.0f, map, mapX, &dir);
	//drawplayer(px,py);
	player(&playerpos, map, mapX);
	// Return to debug menu if Q is pressed
	if (CP_Input_KeyDown(KEY_Q)) CP_Engine_SetNextGameState(New_Main_Menu_Init, New_Main_Menu_Update, New_Main_Menu_Exit); // go to game state
}

void GameDriver_Exit(void)
{

}