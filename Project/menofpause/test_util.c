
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
#include "test2.h"

//Declarations (we need this trust me bro)
void switch_level(void);

//-----GLOBALS
CP_Vector playerPos;
CP_Vector* ptr_playerPos = &playerPos;
int level = 1;

void test_util_Init(void) {
	//init struct pos
	playerPos.x = 800;
	playerPos.y = 450;
}
void test_util_Update(void) {
	switch_level();
}

void test_util_Exit(void) {}

CP_Vector* fetch_pos(void) {
	//return current coords of player using ptr
	return ptr_playerPos;
}

void going_up(void) {
	//updates playerPos
	playerPos.y += 900;
	//proceed to next level
	level++;
	switch_level();
}

void going_down(void) {
	//updates playerPos
	playerPos.y -= 900;
	//go back to prev level
	level--;
	switch_level();
}

//switch case to swap levels
void switch_level(void) {
	switch (level) {
		case 1:
			CP_Engine_SetNextGameState(test_Init, test_Update, test_Exit); break;
		case 2:
			CP_Engine_SetNextGameState(test2_Init, test2_Update, test2_Exit); break;
	}
}