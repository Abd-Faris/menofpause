#pragma once

#include "cprocessing.h"
#include "utils.h"
#include "control.h"
#include "enemy.h"
#include "Levels.h"
#include "Levels_Var.h"
#include "newmainmenu.h"
#include "lose.h"

extern lives;
int dir3 = 0;
CP_Vector playerpos, enemypos, keypos, gatepos, endpos, portalkey, portalpos1, portalpos2;
int map3X = 16, map3Y = 9, map3S = 100;
int map3[] =
{
	1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
	1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,1,
	1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,1,
	1,0,0,0,1,0,0,0,0,0,0,1,1,1,1,1,
	1,0,0,0,1,0,0,0,0,0,0,3,0,0,6,1,
	1,0,0,0,1,0,0,0,0,0,0,1,1,1,1,1,
	1,0,1,0,1,0,0,0,0,0,0,0,0,0,0,1,
	1,0,1,0,1,0,0,0,0,0,0,0,0,4,0,1,
	1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,

};
void Level_3_Init(void)
{
	playerpos = CP_Vector_Set(150, 150);

	enemypos = CP_Vector_Set(1050, 150);

	keypos = CP_Vector_Set(750, 350);

	gatepos = CP_Vector_Set(1350, 450);

	endpos = CP_Vector_Set(1450, 450);

	portalkey = CP_Vector_Set(350, 750);

	portalpos1 = CP_Vector_Set(150, 750);

	portalpos2 = CP_Vector_Set(1450, 150);
}


void Level_3_Update(void)
{
	CP_Graphics_ClearBackground(CP_Color_Create(128, 128, 128, 255));
	drawmap(map3, &map3X, &map3Y, &map3S);
	
	//drawkey(&keypos, &map3S);
	//drawgate(&gatepos, &map3S);
	//drawgend(&endpos, &map3S);
	drawportalkey(&portalkey, &map3S);
	drawgportal(&portalpos1, &map3S);
	drawgportal(&portalpos2, &map3S);
	enemyvert(&enemypos, 70.0f, map3, map3X, &dir3);
	player(&playerpos, map3S, map3, map3X);
	if (lives == 0) {
		CP_Engine_SetNextGameState(lose_Init, lose_Update, lose_Exit);
	}

	// Return to debug menu if Q is pressed
	if (CP_Input_KeyDown(KEY_Q))
	{
		reset_game();
		//CP_Engine_SetNextGameState(Level_Menu_Init, Level_Menu_Update, Level_Menu_Exit); // go to game state
		CP_Engine_SetNextGameState(giveup_Init, giveup_Update, giveup_Exit);

	}
}

void Level_3_Exit(void)
{

}