
//-----------------Men-Of-Pause------------------
// file:	test.c
// author:	[Men of Pause]
// 
// brief:	prints screen 1 for level 1
//			CP_Vector here is created in test_utils.c
// 
//-----------------------------------------------

#include "cprocessing.h"
#include "debugmenu.h"
#include "test_util.h"
#include "control.h"

//-----GLOBALS
CP_Vector* player_pos;

struct checkpoint {
	float x;
	float y;
	float width;
	float height;
};

//init new cp
struct checkpoint cp1 = {
	.x = 800,
	.y = 450,
	.width = 100,
	.height =100
};

void test2_Init(void) {
	//fetch player pos CP_Vector from utils
	//player_pos is a POINTER to CP_Vector
	player_pos = fetch_pos();
}
void test2_Update(void) {
	CP_Graphics_ClearBackground(CP_Color_Create(0, 150, 0, 255)); //grey bg
	CP_Settings_Fill(CP_Color_Create(0, 0, 255, 255)); CP_Graphics_DrawCircle(player_pos->x, player_pos->y, 100); //draws player

	//print cp
	CP_Settings_Fill(CP_Color_Create(0, 0, 255, 255)); CP_Graphics_DrawRect(cp1.x, cp1.y, cp1.width, cp1.height); //draws cp

	//movement for player, function in controls.c
	movePlayerV(player_pos);
	//checks if player goes out of screen upwards
	if (player_pos->y > 900) {
		//move player to bottom of screen
		going_down();
	}

	// Return to debug menu if Q is pressed
	if (CP_Input_KeyDown(KEY_Q)) CP_Engine_SetNextGameState(debug_Menu_Init, debug_Menu_Update, debug_Exit);
}

void test2_Exit(void) {}


//void drawCP(struct checkpoint) {
	
//}
