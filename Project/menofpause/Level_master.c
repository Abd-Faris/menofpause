#pragma once
// -----------------------------Gloomy's Escape----------------------------- //
// File:	Level_Master.c
// Authors:	[Men of Pause]
// Brief:	This file contains the computation for anything back-end related
//			to the game. This ranges from difficulty settings, lives left, etc
// 
// ------------------------------------------------------------------------- //


// ------INCLUDE FILES------------------------------------------------------ //
#include "cprocessing.h"
#include "control.h"
#include "enemy.h"
#include "Levels.h"
#include "Levels_Var.h"
#include "newmainmenu.h"
#include "lose.h"
#include <stdlib.h>
#include <stdio.h>
// Global Variables
CP_Font pixel;
int screen = 1;
int diff = 0, lives = 0;
int die = 0;
struct Position home = {0, 0};
extern CP_Sound bgmusic;
CP_Image showlevel;

int mapX =0, mapY=0, mapS=100;
int map[MAX_MAP_SIZE] = { 0 };
int usercount = 0;
int keycount = 0;
int gatecount = 0;
int endcount = 0;
int enemycount = 0;
int checkpointcount = 0;
int portalcount = 0;
int playerkeys = 0;
int inttime;
int min;
int levelstate = none;
char mapfilename[Max_character];
float currentElapsedTime;
static float totalElapsedTime = 0;
#define time_limit 601.0f
float cooldown = time_limit;
int time_running = 1;
int minutes = 0;
int seconds = 0;

struct obj userinfo, gateinfo[Max_entity], endinfo;
struct Position keyinfo[Max_entity], checkpointinfo[Max_entity], spawnpos;
struct Portal portalinfo[Max_entity];
struct enemy enemyinfo[Max_entity];

//declarations (we need this trust me frfr)
void level_select(void);


void Level_master_Init(void) {}

void Level_master_Update(void) {
	//change level
	level_select();

}

void Level_master_Exit(void) {}

struct Position* fetchHome(void) {
	return &home;
}

// ----------------------------------- COMPUTATION -------------------------------- //

// ~ Brief:	Manages the level thats being displayed using IDs
//			The least significant digit represnts the screen. The remaining digits
//			represent the level number
void level_select(void) {
	switch (screen) {
	case 1: //level screen
		CP_Engine_SetNextGameState(Level_Menu_Init, Level_Menu_Update, Level_Menu_Exit); break;
	case 11: //level 1
		CP_Engine_SetNextGameState(Level_1_Init, Level_1_Update, Level_1_Exit); break;
	case 21: //level 2
		CP_Engine_SetNextGameState(Level_2_Init, Level_2_Update, Level_2_Exit); break;
	case 31: //level 3
		CP_Engine_SetNextGameState(Level_3_Init, Level_3_Update, Level_3_Exit); break; 
	case 41: //level 4
		CP_Engine_SetNextGameState(Level_4_Init, Level_4_Update, Level_4_Exit); break;
	case 51: //level 5
		CP_Engine_SetNextGameState(Level_5_Init, Level_5_Update, Level_5_Exit); break;
	case 61: //level 6
		CP_Engine_SetNextGameState(Level_6_Init, Level_6_Update, Level_6_Exit); break;
	case 71: //level 7
		CP_Engine_SetNextGameState(Level_7_Init, Level_7_Update, Level_7_Exit); break;
	case 81: //level 8
		CP_Engine_SetNextGameState(Level_8_Init, Level_8_Update, Level_8_Exit); break;
	case 91: //level 9
		CP_Engine_SetNextGameState(Level_9_Init, Level_9_Update, Level_9_Exit); break;
	case 101: //level 10
		CP_Engine_SetNextGameState(Level_10_Init, Level_10_Update, Level_10_Exit); break;
	case 111: //level 11
		CP_Engine_SetNextGameState(Level_11_Init, Level_11_Update, Level_11_Exit); break;
	case 121: //level 12
		CP_Engine_SetNextGameState(Level_12_Init, Level_12_Update, Level_12_Exit); break;
	case 131: //level 13
		CP_Engine_SetNextGameState(Level_13_Init, Level_13_Update, Level_13_Exit); break;
	case 141: //level 14
		CP_Engine_SetNextGameState(Level_14_Init, Level_14_Update, Level_14_Exit); break;
	case 151: //level 15
		CP_Engine_SetNextGameState(Level_15_Init, Level_15_Update, Level_15_Exit); break; 
	default: //default case
		// cuts bg music
		CP_Sound_Free(bgmusic);
		CP_Engine_SetNextGameState(win_Init, win_Update, win_Exit);

	}
}

// ~ Brief:	Increases screen to the ID of the next level
void next_level(void) {
	screen = ((screen / 10)*10) + 11;
	level_select();
}

// ~ Brief:	Increases screen to the ID of the next screen. Made initially to
//			include support for multi-screen levels. This function ended up
//			being unused.
void next_screen(int num) {
	screen += num;
	level_select();
}

// ~ Brief:	Increases screen to the ID of the next screen. Made initially to
//			include support for multi-screen levels. This function ended up
//			being unused.
void reset_game(void) {
	screen = 1;
	totalElapsedTime = 0.0f;
	currentElapsedTime = 0.0f;

	cooldown = time_limit;
	time_running = 1;

	if (lives == 0) {
	lives = die;
	die = 0;
	}
}

// ~ Brief:	Manages the computation required when the player dies
void player_deathtest(CP_Vector* playerpos, struct Position* spawn, struct Position keys[], int keysize, int* playerkeys) {
	//respawn all keys
	for (int i = 0; i < keysize; i++) {
		keys[i].print = 1;
	}
	//remove keys from player
	*playerkeys = 0;
	//increment death count
	die++;
	//decrement life count
	lives--;
	//anchor lives to 0
	if (lives < 0) {
		lives = 0;
	}
	//reset player pos
	playerpos->x = spawn->x;
	playerpos->y = spawn->y;
}

// ~ Brief:	Manages the lives the player has depending on the difficulty
//			selected
void difficulty(int game_diff) {
	diff = game_diff; //0, 1, 2 or 3

	if (diff == 2) { //hard mode 10 lives
		lives = 10;
	}
	else if (diff == 3) { //hc mode  1 life
		lives = 1;
	}

}

// ~ Brief:	Allows for the fetching of the current difficulty
int game_difficulty(void) {
	return diff;
}

// ~ Brief:	Displays the level number to the screen in-game
void level_display(void) {
	//load asset
	showlevel = CP_Image_Load("Assets/graphics/levels.png");

	//display level
	CP_Image_Draw(showlevel, 1500, 860, 150, 60, 255);
	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	char buffer[255] = { 0 };
	sprintf_s(buffer, 255, "LEVEL %d", screen / 10);
	CP_Font_DrawText(buffer, 1500, 865);
}

// ~ Brief:	Displays the death count/limit to the screen in-game
void death_count(void) {

	CP_Settings_TextSize(40.0f);

	if (diff == 0 || diff == 1) { //print death count for easy and medium
		CP_Font_Set(CP_Font_Load("Assets/BoldPixels.ttf"));
		CP_Settings_Fill(CP_Color_Create(255, 255, 255, 255));
		char buffer[255] = { 0 };
		sprintf_s(buffer, 255, "Deaths : %d", die);
		CP_Font_DrawText(buffer, 1450, 50);
		lives = -1;
	}

	if (diff == 2 || diff == 3) { //print life count for hard and hc
		CP_Font_Set(CP_Font_Load("Assets/BoldPixels.ttf"));
		CP_Settings_Fill(CP_Color_Create(255, 255, 255, 255));
		char buffer[255] = { 0 };
		sprintf_s(buffer, 255, "Lives : %d", lives);
		CP_Font_DrawText(buffer, 1450, 50);

	}
}

// ~ Brief:	Displays time taken/left to the screen in-game
void timer(void) {
	//set font size
	CP_Settings_TextSize(40.0f);
	//prints time taken for easy and medium
	if (diff == 0 || diff == 1) {
		//gets total time
		currentElapsedTime = CP_System_GetDt();
		totalElapsedTime += currentElapsedTime;
		inttime = (int)totalElapsedTime % 60;
		min = (int)totalElapsedTime / 60;

		CP_Font_Set(CP_Font_Load("Assets/BoldPixels.ttf"));
		char buffer[16] = { 0 };
		sprintf_s(buffer, 16, "%02d : %02d", min, inttime);
		CP_Color white = CP_Color_Create(255, 255, 255, 255);
		CP_Settings_Fill(white);
		CP_Font_DrawText(buffer, 800.0f, 50.0f);
	}
	//prints time left for hard and hardcore
	if (diff == 2 || diff == 3) {
		if (time_running == 1) {
			if (cooldown > 0.0f) {
				float dt = CP_System_GetDt();
				cooldown -= dt;
				if (cooldown <= 0.0f) {
					cooldown = 0;
					time_running = 0;
					CP_Engine_SetNextGameState(lose_Init, lose_Update, lose_Exit);
				}
			}
		}
		//gets total time
		int total_seconds = (int)cooldown;
		minutes = total_seconds / 60;
		seconds = total_seconds % 60;
		currentElapsedTime = CP_System_GetDt();
		totalElapsedTime += currentElapsedTime;
		inttime = (int)totalElapsedTime % 60;
		min = (int)totalElapsedTime / 60;
		CP_Color white = CP_Color_Create(255, 255, 255, 255);
		CP_Settings_Fill(white);
		char time[16] = { 0 };
		sprintf_s(time, 16, "%02d : %02d", minutes, seconds);
		CP_Font_DrawText(time, 800.0f, 50.0f);
	}
}
