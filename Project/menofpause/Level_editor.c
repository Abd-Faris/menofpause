#include "cprocessing.h"
#include "utils.h"
#include "control.h"
#include "enemy.h"
#include "Levels.h"
#include "Levels_Var.h"

int mapX = 32, mapY = 18, mapS = 50;
int map[576];

void mapedit(int map[], int *mapX, int *mapS) {
	int x = 0, y = 0;
	if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT)) {
		x = (int)CP_Input_GetMouseX() / *mapS;
		y = (int)CP_Input_GetMouseY() / *mapS;
		map[y * *mapX + x] = 1;
	}
	if (CP_Input_MouseTriggered(MOUSE_BUTTON_RIGHT)) {
		x = (int)CP_Input_GetMouseX() / *mapS;
		y = (int)CP_Input_GetMouseY() / *mapS;
		map[y * *mapX + x] = 0;
	}
	
}

void drawmapstroke(int map[], int* mapX, int* mapY, int* mapS) {
	int x, y, xo, yo;
	CP_Color white = CP_Color_Create(255, 255, 255, 255);
	CP_Color grey = CP_Color_Create(125, 125, 125, 255);

	for (y = 0; y < *mapY; y++) {// check for row
		for (x = 0; x < *mapX; x++) {//check for collum
			switch (map[y * *mapX + x]) {
			case 1:
				CP_Settings_Fill(white);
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
	
}

void Level_editor_Update(void) {
	CP_Graphics_ClearBackground(CP_Color_Create(200, 200, 240, 255));
	mapedit(map, &mapX, &mapS);
	drawmapstroke(map, &mapX, &mapY, &mapS);
	if (CP_Input_KeyDown(KEY_Q)) CP_Engine_SetNextGameState(Level_Menu_Init, Level_Menu_Update, Level_Menu_Exit);; // go to game state
}

void Level_editor_Exit(void) {

}