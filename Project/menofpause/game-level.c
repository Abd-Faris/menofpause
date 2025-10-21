#include "cprocessing.h"
#include "utils.h"
#include "mainmenu.h"
#include "math.h"
#define PI 3.1415926535

float px, py,pdx,pdy,pa;
float speed = 300;

int mapX = 16, mapY = 9, mapS = 100;
int map[] =
{
	1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
	1,3,0,1,0,0,0,0,0,0,0,0,0,0,0,1,
	1,0,0,1,0,1,1,1,1,0,0,0,0,0,0,1,
	1,0,0,1,0,0,0,0,1,0,0,0,0,0,0,1,
	1,0,0,1,0,0,0,0,1,0,0,0,0,0,2,1,
	1,0,0,1,0,1,0,0,0,0,0,0,0,0,0,1,
	1,0,0,0,0,1,0,0,0,0,0,0,0,0,0,1,
	1,0,0,0,0,1,0,0,0,0,0,0,0,0,0,1,
	1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
	
};


void drawmap(){
	CP_Color white = CP_Color_Create(255, 255, 255, 255);
	CP_Color black = CP_Color_Create(0, 0, 0, 255);
	CP_Color green = CP_Color_Create(0, 255, 0, 255);
	CP_Color red = CP_Color_Create(255, 0, 0, 255);
	int x, y, xo, yo;
	int	rectlength=100;
	for (y = 0; y < mapY; y++) {// check for row
		for (x = 0; x < mapX; x++) {//check for collum
			switch (map[y * mapX + x]) {// check index, can add more number if want something else(in map[])
			case 1:
				CP_Settings_Fill(white);
				break;
			case 2:
				CP_Settings_Fill(green);
				break;
			case 3:
				CP_Settings_Fill(red);
				break;
			default:
				CP_Settings_Fill(black);
				break;
			}
			xo = (x * mapS); 
			yo = (y * mapS);
			CP_Settings_RectMode(CP_POSITION_CENTER);
			//CP_Settings_NoStroke();
			CP_Graphics_DrawRect(xo+mapS/2, yo+ mapS / 2, rectlength, rectlength);
		}
	}
}

void drawplayer() {
    CP_Color blue = CP_Color_Create(0, 0, 255, 255);

    CP_Settings_Fill(blue);
	CP_Settings_RectMode(CP_POSITION_CENTER);
    CP_Graphics_DrawRect(px, py, 50.0f, 50.0f);
}

void colission(){
	int mx, my, mp, mx_oP, my_oP, mx_oN, my_oN, offset;// this stuff checks if there is a tile that is white or black and resets it to starting position
	mx = px / 100;
	my = py / 100;
	offset = 27;// offset is slightly more than half the palyer length
	mx_oP = (px + offset) / 100;
	my_oP = (py + offset) / 100;
	mx_oN = (px - offset) / 100;
	my_oN = (py - offset) / 100;

	if (map[my * mapX + mx_oP] == 1 || map[my * mapX + mx_oN] == 1 || map[my_oP * mapX + mx] == 1 || map[my_oN * mapX + mx] == 1) {
		px = 150, py = 150;
	}

	if (map[my * mapX + mx_oP] == 2 || map[my * mapX + mx_oN] == 2 || map[my_oP * mapX + mx] == 2 || map[my_oN * mapX + mx] == 2) {
		CP_Engine_SetNextGameState(Main_Menu_Init, Main_Menu_Update, Main_Menu_Exit);
	}
}

void keypress() {

	

	if (CP_Input_KeyDown(KEY_D)) {
		px += speed * CP_System_GetDt();
		colission();
	}
	if (CP_Input_KeyDown(KEY_A)) {
		px -= speed * CP_System_GetDt();
		colission();
	}
	if (CP_Input_KeyDown(KEY_S)) {
		py += speed * CP_System_GetDt();
		colission();
	}
	if (CP_Input_KeyDown(KEY_W)) {
		py -= speed * CP_System_GetDt();
		colission();
	}
}

void GameLevel_Init(void)
{
    px = 150, py = 150;
	pdx = cos(pa) * 5;
	pdy = sin(pa) * 5;
}


void GameLevel_Update(void)
{
	CP_Graphics_ClearBackground(CP_Color_Create(128, 128, 128, 255));
	keypress();
	drawmap();
    drawplayer();

}

void GameLevel_Exit(void)
{

}