#pragma once
// -----------------------------Gloomy's Escape----------------------------- //
// File:	Level_editor_select.c
// Authors:	[Men of Pause]
// Brief:	This file displays the option to edit various mapfiles in level
//			editor
// 
// ------------------------------------------------------------------------- //


// ------INCLUDE FILES------------------------------------------------------ //

#include "cprocessing.h"
#include "control.h"
#include "Levels.h" //all level declarations
#include "Levels_Var.h"
#include "newmainmenu.h" //freeMusic()
// Global Variables
CP_Font myfont;
CP_Image levelmenusizebg, levelbutton1, levelbutton2, levelbutton3, levelbutton4;
CP_Vector map1button, map2button, map3button;
float buttonheight, buttonwidth;


void Level_editor_select_Init(void)

{
	//loads assets
	CP_Settings_ImageMode(CP_POSITION_CENTER);
	levelmenusizebg = CP_Image_Load("Assets/graphics/mainmenubg.png");
	levelbutton3 = CP_Image_Load("Assets/graphics/levelmenubutton3.png");
	myfont = (CP_Font_Load("Assets/BoldPixels.ttf"));
	//CP Settings
	CP_Settings_Stroke(CP_Color_Create(0, 0, 0, 255));
	CP_Settings_RectMode(CP_POSITION_CENTER); // draws rectangle from its center
	CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER, CP_TEXT_ALIGN_V_BASELINE); // aligns text
	CP_Settings_TextSize(CP_System_GetWindowWidth() / 25.0f); // text size
	//sets position of buttons
	map1button = CP_Vector_Set(800, 225);
	map2button = CP_Vector_Set(800, 450);
	map3button = CP_Vector_Set(800, 675);
	buttonheight = 200;
	buttonwidth = 500;
}

void Level_editor_select_Update(void)
{
	//draws buttons
	CP_Image_Draw(levelmenusizebg, (float)800, (float)450, (float)CP_Image_GetWidth(levelmenusizebg), (float)CP_Image_GetHeight(levelmenusizebg), 255);
	CP_Font_Set(myfont);// sets the font
	
	CP_Image_Draw(levelbutton3, map1button.x, map1button.y, buttonwidth, buttonheight, 255);
	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("map1", map1button.x, map1button.y);
	CP_Settings_NoFill();
	
	CP_Image_Draw(levelbutton3, map2button.x, map2button.y, buttonwidth, buttonheight, 255); //editbutton
	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("map2", map2button.x, map2button.y);
	CP_Settings_NoFill();
	
	CP_Image_Draw(levelbutton3, map3button.x, map3button.y, buttonwidth, buttonheight, 255); //editbutton
	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("map3", map3button.x, map3button.y);
	CP_Settings_NoFill();

	//detects button on-click
	if (IsAreaClicked(map1button.x, map1button.y, buttonwidth, buttonheight, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
		CP_Image_Draw(levelbutton4, map1button.x, map1button.y, buttonwidth, buttonheight, 255);
		CP_Font_DrawText("map1", map1button.x, map1button.y);
	}

	if (IsAreaClicked(map2button.x, map2button.y, buttonwidth, buttonheight, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
		CP_Image_Draw(levelbutton4, map2button.x, map2button.y, buttonwidth, buttonheight, 255);
		CP_Font_DrawText("map2", map2button.x, map2button.y);
	}

	if (IsAreaClicked(map3button.x, map3button.y, buttonwidth, buttonheight, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
		CP_Image_Draw(levelbutton4, map3button.x, map3button.y, buttonwidth, buttonheight, 255);
		CP_Font_DrawText("map3", map3button.x, map3button.y);
	}

	//button on-click collision	
	if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT)) { // when left click
		if (IsAreaClicked(map1button.x, map1button.y, buttonwidth, buttonheight, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
			freeMusic();
			strcpy_s(mapfilename, Max_character,"Maps/maptest1.txt");
			if (levelstate == edit) {
				CP_Engine_SetNextGameState(Level_editor_Init, Level_editor_Update, Level_editor_Exit); // go to game state
			}
			else if (levelstate == tester) {
				CP_Engine_SetNextGameState(Level_Test_Init, Level_Test_Update, Level_Test_Exit);
			}
		}

		if (IsAreaClicked(map2button.x, map2button.y, buttonwidth, buttonheight, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
			freeMusic();
			strcpy_s(mapfilename, Max_character, "Maps/maptest2.txt");
			if (levelstate == edit) {
				CP_Engine_SetNextGameState(Level_editor_Init, Level_editor_Update, Level_editor_Exit); // go to game state
			}
			else if (levelstate == tester) {
				CP_Engine_SetNextGameState(Level_Test_Init, Level_Test_Update, Level_Test_Exit);
			}
		}
		if (IsAreaClicked(map3button.x, map3button.y, buttonwidth, buttonheight, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
			freeMusic();
			strcpy_s(mapfilename, Max_character, "Maps/maptest3.txt");
			if (levelstate == edit) {
				CP_Engine_SetNextGameState(Level_editor_Init, Level_editor_Update, Level_editor_Exit); // go to game state
			}
			else if (levelstate == tester) {
				CP_Engine_SetNextGameState(Level_Test_Init, Level_Test_Update, Level_Test_Exit);
			}
		}
	}
	//go to previous game state on keybind press
	if (CP_Input_KeyTriggered(KEY_Q)) {
		CP_Engine_SetNextGameState(Level_Menu_Init, Level_Menu_Update, Level_Menu_Exit);
	}
}

void Level_editor_select_Exit(void){
	CP_Graphics_ClearBackground(CP_Color_Create(0, 0, 0, 255));
}
