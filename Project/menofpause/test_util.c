
//-----------------Men-Of-Pause------------------
// file:	structs.c
// author:	[Men of Pause]
// 
// brief:	file containing all structs needed
//			for game
// 
//-----------------------------------------------

#include "cprocessing.h"
#include "debugmenu.h"
#include "test.h"

//-----GLOBALS
CP_Vector playerPos;
CP_Vector* ptr_playerPos = &playerPos;

void test_util_Init(void) {
	//init struct pos
	playerPos.x = 800;
	playerPos.y = 450;
}
void test_util_Update(void) {
	//loads screen 1
	CP_Engine_SetNextGameState(test_Init, test_Update, test_Exit);
}

void test_util_Exit(void) {}

CP_Vector* fetch_pos(void) {
	//return current coords of player using ptr
	return ptr_playerPos;
}

void going_up(void) {
	//updates playerPos
	playerPos.y += 900;
}
