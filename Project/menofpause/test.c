
// -----------------------------Gloomy's Escape----------------------------- //
// File:	test.c
// Authors:	[Men of Pause]
// Brief:	prints screen 1 for level 1
//			CP_Vector here is created in test_utils.c
// 
// ------------------------------------------------------------------------- //

#include "cprocessing.h"
#include "debugmenu.h" //previous menu
#include "test_util.h" //fetch_pos(), going_up(), going_down()
#include "control.h" //movePlayerV()
#include "Levels.h" //previous menu

//-----GLOBALS
CP_Vector* player_pos;
CP_Sound mega = NULL;
int maptest[] =
{
	1,1,1,1,1,1,0,0,1,1,1,1,1,1,1,1,
	1,1,1,1,1,1,0,0,1,1,1,1,1,1,1,1,
	1,1,1,1,1,1,0,0,1,1,1,1,1,1,1,1,
	1,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,
	1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
	1,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,
	1,1,1,1,1,1,0,0,1,1,1,1,1,1,1,1,
	1,1,1,1,1,1,0,0,1,1,1,1,1,1,1,1,
	1,1,1,1,1,1,0,0,1,1,1,1,1,1,1,1,

};
void test_Init(void) {
	//fetch player pos CP_Vector from utils
	//player_pos is a POINTER to a type CP_Vector
	 player_pos = fetch_pos();
	 mega = CP_Sound_Load("Assets/mega.wav");
}
void test_Update(void) {
	//prints level
	CP_Graphics_ClearBackground(CP_Color_Create(150, 150, 150, 255)); //grey bg
	CP_Settings_Fill(CP_Color_Create(0, 0, 255, 255)); //CP_Graphics_DrawCircle(player_pos->x, player_pos->y, 100); //draws player
	int x = 16, y = 9, z = 100;
	drawmap(maptest, &x, &y, &z);

	//movement for player, function in controls.c
	//movePlayerV(player_pos);
	player(player_pos, 100, maptest, 16);

	//checks if player goes out of screen upwards
	if (player_pos->y < 0) {
		//move player to bottom of screen
		going_up();
	}

	// Return to debug menu if Q is pressed
	if (CP_Input_KeyDown(KEY_Q)) CP_Engine_SetNextGameState(debug_Menu_Init, debug_Menu_Update, debug_Exit);

	if (CP_Input_KeyTriggered(KEY_E)) CP_Sound_Play(mega);
}

void test_Exit(void) {
	CP_Sound_Free(mega);
}
