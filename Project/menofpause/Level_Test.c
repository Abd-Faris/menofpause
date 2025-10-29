#include "cprocessing.h"
#include "utils.h"
#include "control.h"
#include "enemy.h"
#include "Levels.h"
#include "Levels_Var.h"

CP_Vector playerpos, keypos, gatepos, endpos;
void Level_Test_Init(void)
{
	playerpos = CP_Vector_Set(playerVar[1], playerVar[2]);

	keypos = CP_Vector_Set(keyVar[1], keyVar[2]);

	gatepos = CP_Vector_Set(gateVar[1], gateVar[2]);

	endpos = CP_Vector_Set(endVar[1], endVar[2]);
}


void Level_Test_Update(void)
{
	CP_Graphics_ClearBackground(CP_Color_Create(128, 128, 128, 255));
	drawmap(map, &mapX, &mapY, &mapS);
	if (keyVar[0] >= 1) {
		drawkey(&keypos);
	}
	if (gateVar[0] >= 1) {
		drawgate(&gatepos);
	}
	if (endVar[0] >= 1) {
		drawgend(&endpos);
	}
	if (playerVar[0] == 1){
		player(&playerpos, map, mapX);
	}
	if (CP_Input_KeyDown(KEY_Q)) CP_Engine_SetNextGameState(Level_Menu_Init, Level_Menu_Update, Level_Menu_Exit);; // go to game state

}

void Level_Test_Exit(void)
{

}
