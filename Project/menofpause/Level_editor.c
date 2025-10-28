#include "cprocessing.h"
#include "utils.h"
#include "control.h"
#include "enemy.h"
#include "Levels.h"

int mapX = 16, mapY = 9, mapS = 100;
int map[] =
{
	1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
	1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
	1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
	1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
	1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
	1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
	1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
	1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
	1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,

};

void mapedit(int map[], int* mapX, int* mapS) {
	int x = 0, y = 0;
	if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT)) {
		x = (int)CP_Input_GetMouseX() / 100;
		y = (int)CP_Input_GetMouseY() / 100;
		map[y * *mapX + x] = 1;
	}
	if (CP_Input_MouseTriggered(MOUSE_BUTTON_RIGHT)) {
		x = (int)CP_Input_GetMouseX() / 100;
		y = (int)CP_Input_GetMouseY() / 100;
		map[y * *mapX + x] = 0;
	}
	
}

void Level_editor_Init(void) {
	
}

void Level_editor_Update(void) {
	CP_Graphics_ClearBackground(CP_Color_Create(200, 200, 240, 255));
	mapedit(map, &mapX, &mapS);
	drawmap(map, &mapX, &mapY, &mapS);
	if (CP_Input_KeyDown(KEY_Q)) CP_Engine_SetNextGameState(Level_Menu_Init, Level_Menu_Update, Level_Menu_Exit);; // go to game state
}

void Level_editor_Exit(void) {

}