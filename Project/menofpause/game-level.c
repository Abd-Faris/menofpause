#include "cprocessing.h"
#include "utils.h"
#include "mainmenu.h"
#include "math.h"
#define PI 3.1415926535

//can ignore the stuff in the multi line quotes

float px, py,pdx,pdy,pa;
float speed = 300;

int mapX = 16, mapY = 9, mapS = 100;
int map[] =
{
	1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
	1,0,0,1,0,0,0,0,0,0,0,0,0,0,0,1,
	1,0,0,1,0,0,0,0,0,0,0,0,0,0,0,1,
	1,0,0,1,0,0,0,0,1,1,0,0,0,0,0,1,
	1,0,0,0,0,0,0,0,1,1,0,0,0,0,0,1,
	1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
	1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
	1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
	1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
	
};
/*
void rays() {
	int mx, my, mp;
	mx = (int) px/100;
	my = (int) py/100;
	mp = my * mapX + mx;
	if (mp>0 && mp <= (mapX * mapY) && map[mp] == 1) {
		px = 300, py = 650;
	}
}
*/

void drawmap(){
	CP_Color white = CP_Color_Create(255, 255, 255, 255);
	CP_Color black = CP_Color_Create(0, 0, 0, 255);
	int x, y, xo, yo;
	int	rectlength=100;
	for (y = 0; y < mapY; y++) {// check for row
		for (x = 0; x < mapX; x++) {//check for collum
			if (map[y * mapX + x] == 1) {// check index if 1 or 0, can add more number if want something else(in map[])
				CP_Settings_Fill(white);
			}
			else {
				CP_Settings_Fill(black);
			}
			xo = (x * mapS); 
			yo = (y * mapS);
			CP_Settings_RectMode(CP_POSITION_CENTER);
			CP_Settings_NoStroke();
			CP_Graphics_DrawRect(xo+mapS/2, yo+ mapS / 2, rectlength, rectlength);
		}
	}
}

void drawplayer() {
    CP_Color blue = CP_Color_Create(0, 0, 255, 255);

    CP_Settings_Fill(blue);
	CP_Settings_RectMode(CP_POSITION_CENTER);
    CP_Graphics_DrawRect(px, py, 10.0f, 10.0f);
/*
	CP_Settings_Stroke(blue);
	CP_Graphics_DrawLine(px, py, px + pdx * 5, py + pdy * 5);
*/
}

void keypress() {
/*
	if (CP_Input_KeyDown(KEY_A)) {
		pa -= 6 * CP_System_GetDt();
		if (pa < 0) {
			pa += 2 * PI;
		}
		pdx = cos(pa) * 5;
		pdy = sin(pa) * 5;
	}
	if (CP_Input_KeyDown(KEY_D)) {
		pa += 6 * CP_System_GetDt();
		if (pa>2*PI) {
			pa -= 2 * PI;
		}
		pdx = cos(pa) * 5; 
		pdy = sin(pa) * 5;
	}

	if (CP_Input_KeyDown(KEY_S)) {
		px -= (pdx*60) * CP_System_GetDt();
		py -= (pdy * 60) * CP_System_GetDt();
	}
	if (CP_Input_KeyDown(KEY_W)) {
		px += (pdx * 60) * CP_System_GetDt();
		py += (pdy * 60) * CP_System_GetDt();
	}
*/
	int mx, my, mp, mx_oP,my_oP,mx_oN, my_oN, offset;// this stuff checks if there is a tile that is white or black and resets it to starting position
	mx = px / 100; 
	my = py / 100;
	offset = 7;// offset is slightly more than half the palyer length
	mx_oP = (px + offset) / 100;
	my_oP = (py + offset) / 100;
	mx_oN = (px - offset) / 100;
	my_oN = (py - offset) / 100;

	if (CP_Input_KeyDown(KEY_D)) {
		px += speed * CP_System_GetDt();
		if (map[my * mapX + mx_oP ] == 1) {
			px = 300, py = 650;
		}
	}
	if (CP_Input_KeyDown(KEY_A)) {
		px -= speed * CP_System_GetDt();
		if (map[my * mapX + mx_oN] == 1) {
			px = 300, py = 650;
		}
	}
	if (CP_Input_KeyDown(KEY_S)) {
		py += speed * CP_System_GetDt();
		if (map[my_oP * mapX + mx] == 1) {
			px = 300, py = 650;
		}
	}
	if (CP_Input_KeyDown(KEY_W)) {
		py -= speed * CP_System_GetDt();
		if (map[my_oN * mapX + mx] == 1) {
			px = 300, py = 650;
		}
	}
}

void Game_Init(void)
{
    px = 300, py = 650;
	pdx = cos(pa) * 5;
	pdy = sin(pa) * 5;
}


void Game_Update(void)
{
	CP_Graphics_ClearBackground(CP_Color_Create(128, 128, 128, 255));
	keypress();
	drawmap();
    drawplayer();
	//rays();
}

void Game_Exit(void)
{

}