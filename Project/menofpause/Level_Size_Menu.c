#pragma once
// -----------------------------Gloomy's Escape----------------------------- //
// File:	Level_Size_Menu.c
// Authors:	[Men of Pause]
// Brief:	This file contains a choice for a big or a small map to a user who 
//			intends to create a new level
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
CP_Vector bigbutton, smallbutton;


void Level_Menu_Size_Init(void)
{
	//loads assets
	CP_Settings_ImageMode(CP_POSITION_CENTER);
	levelmenusizebg = CP_Image_Load("Assets/graphics/mainmenubg.png");
	levelbutton3 = CP_Image_Load("Assets/graphics/levelmenubutton3.png");
	myfont = (CP_Font_Load("Assets/BoldPixels.ttf"));
	//CP settings
	CP_Settings_Stroke(CP_Color_Create(0, 0, 0, 255));
	CP_Settings_RectMode(CP_POSITION_CENTER); // draws rectangle from its center
	CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER, CP_TEXT_ALIGN_V_BASELINE); // aligns text
	CP_Settings_TextSize(CP_System_GetWindowWidth() / 25.0f); // text size
	//sets button position
	smallbutton = CP_Vector_Set(450, 450);
	bigbutton = CP_Vector_Set(1150, 450);

}

void Level_Menu_Size_Update(void)
{
	//print buttons + text
	CP_Image_Draw(levelmenusizebg, (float)800, (float)450, (float)CP_Image_GetWidth(levelmenusizebg), (float)CP_Image_GetHeight(levelmenusizebg), 255);
	CP_Font_Set(myfont);// sets the font
	
	CP_Image_Draw(levelbutton3, 450, 450, 500, 300, 255);
	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("small", smallbutton.x, smallbutton.y);
	CP_Settings_NoFill();

	CP_Image_Draw(levelbutton3, 1150, 450, 500, 300, 255); //editbutton
	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("big", bigbutton.x, bigbutton.y);
	CP_Settings_NoFill();

	//button on-click detection
	//small map
	if (IsAreaClicked(smallbutton.x, smallbutton.y, 500, 300, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
		CP_Image_Draw(levelbutton4, smallbutton.x, smallbutton.y, 500, 300, 255);
		CP_Font_DrawText("small", smallbutton.x, smallbutton.y);
	}
	//big map
	if (IsAreaClicked(bigbutton.x, bigbutton.y, 500, 300, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
		CP_Image_Draw(levelbutton4, bigbutton.x, bigbutton.y, 500, 300, 255);
		CP_Font_DrawText("big", bigbutton.x, bigbutton.y);
	}
	//frees music if button pressed, goes to corresponding gamestate
	if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT)) { // when left click
		if (IsAreaClicked(bigbutton.x, bigbutton.y, 500, 300, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
			freeMusic();
			mapS = 50;
			CP_Engine_SetNextGameState(Level_editor_Init, Level_editor_Update, Level_editor_Exit); // go to game state
		}

		if (IsAreaClicked(smallbutton.x, smallbutton.y, 500, 300, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
			freeMusic();
			mapS = 100;
			CP_Engine_SetNextGameState(Level_editor_Init, Level_editor_Update, Level_editor_Exit); // go to game state
		}
	}
	//return to previous gamestate when keybind pressed
	if (CP_Input_KeyTriggered(KEY_Q)) {
		CP_Engine_SetNextGameState(Level_Menu_Init, Level_Menu_Update, Level_Menu_Exit);
	}
}

void Level_Menu_Size_Exit(void){
}
