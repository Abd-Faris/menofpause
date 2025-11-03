#include "cprocessing.h"
#include "utils.h"
#include "control.h"
#include "enemy.h"
#include "Levels.h"
#include "Levels_Var.h"

CP_Vector playerpos, keypos, gatepos, endpos;

maptestsize = 100;
void Level_Test_Init(void)
{
	for (int y = 0; y < mapY; y++) {// check for row
		for (int x = 0; x < mapX; x++) {
			if (map[y * mapX + x] == 2) {
				playerVar[1] = (x * mapS) + mapS / 2;
				playerVar[2] = (y * mapS) + mapS / 2;
			}
			if (map[y * mapX + x] == 3) {
				gateVar[1] = (x * mapS) + mapS / 2;
				gateVar[2] = (y * mapS) + mapS / 2;
			}
			if (map[y * mapX + x] == 4) {
				keyVar[1] = (x * mapS) + mapS / 2;
				keyVar[2] = (y * mapS) + mapS / 2;
			}
			if (map[y * mapX + x] == 5) {
				endVar[1] = (x * mapS) + mapS / 2;
				endVar[2] = (y * mapS) + mapS / 2;
			}
		}
	}
	playerpos = CP_Vector_Set(playerVar[1], playerVar[2]);

	keypos = CP_Vector_Set(keyVar[1], keyVar[2]);

	gatepos = CP_Vector_Set(gateVar[1], gateVar[2]);

	endpos = CP_Vector_Set(endVar[1], endVar[2]);

	
}


void Level_Test_Update(void)
{
	CP_Graphics_ClearBackground(CP_Color_Create(128, 128, 128, 255));
	drawmap(map, &mapX, &mapY, &mapS);
	drawgate(&gatepos, &maptestsize);
	drawkey(&keypos, &maptestsize);
	drawgend(&endpos, &maptestsize);
	player(&playerpos, 100, map, mapX);

	
	if (CP_Input_KeyDown(KEY_Q)) CP_Engine_SetNextGameState(Level_Menu_Init, Level_Menu_Update, Level_Menu_Exit);; // go to game state

}

void Level_Test_Exit(void)
{

}
