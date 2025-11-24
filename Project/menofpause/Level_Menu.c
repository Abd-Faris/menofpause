#pragma once
// -----------------------------Gloomy's Escape----------------------------- //
// File:	Level_Menu.c
// Authors:	[Men of Pause]
// Brief:	This file displays the difficulty selection menu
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
CP_Image levelmenubg, levelbutton1, levelbutton2, levelbutton3, levelbutton4, backbutton1, backbutton2;
float slide_time = 0.0f;
float slide_duration = 0.5f;

void Level_Menu_Init(void) {

	//load images
	CP_Settings_ImageMode(CP_POSITION_CENTER);
	levelmenubg = CP_Image_Load("Assets/graphics/mainmenubg.png");
	levelbutton1 = CP_Image_Load("Assets/graphics/levelmenubutton1.png");
	levelbutton2 = CP_Image_Load("Assets/graphics/levelmenubutton2.png");
	levelbutton3 = CP_Image_Load("Assets/graphics/levelmenubutton3.png");
	levelbutton4 = CP_Image_Load("Assets/graphics/levelmenubutton4.png");
	backbutton1 = CP_Image_Load("Assets/graphics/backbutton1.png");
	backbutton2 = CP_Image_Load("Assets/graphics/backbutton2.png");
	//load font
	myfont = (CP_Font_Load("Assets/BoldPixels.ttf"));
	//CP Settings
	CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER, CP_TEXT_ALIGN_V_BASELINE); // aligns text
	CP_Settings_TextSize(35.0f);

	//resets slide time to 0
	slide_time = 0.0f;
}

// ~ Brief:	Computes button transition and animation
float buttons_in(float a, float b, float t) {
	return a + t * (b - a); //linear interpolation formula (for smooth transitions)
}

void Level_Menu_Update(void) {
	//draws bg
	CP_Image_Draw(levelmenubg, (float)800, (float)450, (float)CP_Image_GetWidth(levelmenubg), (float)CP_Image_GetHeight(levelmenubg), 255); //draws background
	CP_Font_Set(myfont);

	//compute t
	float dt = CP_System_GetDt();
	slide_time += dt;
	float t = slide_time / slide_duration; 
	if (t > 1.0f) t = 1.0f; //anchors t to 1.0f

	//for top buttons to slide from top
	float y_start_top = -200.0f;
	float y_end_top = 230.0f;
	float current_y_top = buttons_in(y_start_top, y_end_top, t);

	//for bottom buttons to slide from bottom
	float y_start_bottom = 1200.0f;
	float y_end_bottom = 650.0f;
	float current_y_bottom = buttons_in(y_start_bottom, y_end_bottom, t);

	//for back button to slide from left
	float x_start_left = -200.0f;
	float x_end_left = 120.0f;
	float y_end_left = 750.0f;
	float current_x_left = buttons_in(x_start_left, x_end_left, t);


	//---------DRAW BUTTONS-----------//

	CP_Image_Draw(levelbutton1, 237.5, current_y_top, 300, 300, 255); //easybutton

	CP_Settings_Fill(CP_Color_Create(0, 139, 0, 255));
	CP_Font_DrawText("EASY", 237.5, current_y_top + 10.0f);

	CP_Image_Draw(levelbutton1, 612.5, current_y_top, 300, 300, 255); //mediumbutton

	CP_Settings_Fill(CP_Color_Create(139, 128, 0, 255));
	CP_Font_DrawText("MEDIUM", 612.5, current_y_top + 10.0f);

	CP_Image_Draw(levelbutton1, 987.5, current_y_top, 300, 300, 255); //hardbutton

	CP_Settings_Fill(CP_Color_Create(255, 0, 0, 255));
	CP_Font_DrawText("HARD", 987.5, current_y_top + 10.0f);

	CP_Image_Draw(levelbutton1, 1362.5, current_y_top, 300, 300, 255); //hcbutton

	CP_Settings_Fill(CP_Color_Create(139, 0, 0, 255));
	CP_Font_DrawText("HARD", 1362.5, current_y_top - 10.0f);
	CP_Font_DrawText("CORE", 1362.5, current_y_top + 40.0f);

	CP_Image_Draw(levelbutton3, 500, current_y_bottom, 500, 300, 255); //testbutton

	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("LEVEL EDITOR", 500, current_y_bottom + 10.0f); 

	CP_Image_Draw(levelbutton3, 1100, current_y_bottom, 500, 300, 255); //editbutton

	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("LEVEL TESTER", 1100, current_y_bottom + 10.0f);

	CP_Image_Draw(backbutton1, current_x_left, y_end_left, 100, 100, 255); //backbutton


	//--------IMAGE OVERLAY-----------//

	if (t == 1.0f) {

		float final_y_top = 230.0f;
		float final_y_bottom = 650.0f;
		float final_y_left = 750.0f;
		float final_x_left = 120.0f;

		if (IsAreaClicked(237.5, final_y_top, 300, 300, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
			CP_Image_Draw(levelbutton2, 237.5, final_y_top, 300, 300, 255);
			CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
			CP_Font_DrawText("Speed: Slow", 237.5, 175);
			CP_Font_DrawText("Infinite lives", 237.5, 235);
			CP_Font_DrawText("No time limit", 237.5, 295);
		}

		if (IsAreaClicked(612.5, final_y_top, 300, 300, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
			CP_Image_Draw(levelbutton2, 612.5, final_y_top, 300, 300, 255);
			CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
			CP_Font_DrawText("Speed: Fast", 612.5, 175);
			CP_Font_DrawText("Infinite lives", 612.5, 235);
			CP_Font_DrawText("No time limit", 612.5, 295);
		}

		if (IsAreaClicked(987.5, final_y_top, 300, 300, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
			CP_Image_Draw(levelbutton2, 987.5, final_y_top, 300, 300, 255);
			CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
			CP_Font_DrawText("Speed: Fast", 987.5, 175);
			CP_Font_DrawText("Lives: 10", 987.5, 235);
			CP_Font_DrawText("Time: 10 mins", 987.5, 295);
		}

		if (IsAreaClicked(1362.5, final_y_top, 300, 300, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
			CP_Image_Draw(levelbutton2, 1362.5, final_y_top, 300, 300, 255);
			CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
			CP_Font_DrawText("Speed: Fast", 1362.5, 175);
			CP_Font_DrawText("Lives: 1", 1362.5, 235);
			CP_Font_DrawText("Time: 10 mins", 1362.5, 295);
		}

		if (IsAreaClicked(500, final_y_bottom, 500, 300, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
			CP_Image_Draw(levelbutton4, 500, final_y_bottom, 500, 300, 255);
			CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
			CP_Font_DrawText("LEVEL EDITOR", 500, final_y_bottom + 10.0f);
		}

		if (IsAreaClicked(1100, final_y_bottom, 500, 300, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
			CP_Image_Draw(levelbutton4, 1100, final_y_bottom, 500, 300, 255);
			CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
			CP_Font_DrawText("LEVEL TESTER", 1100, final_y_bottom + 10.0f);
		}

		if (IsAreaClicked(final_x_left, final_y_left, 100, 100, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
			CP_Image_Draw(backbutton2, final_x_left, final_y_left, 100, 100, 255);
		}
	}

	//---------BUTTON PRESS----------//


	if (t == 1.0f) {

		float final_y_top = 230.0f;
		float final_y_bottom = 650.0f;
		float final_y_left = 750.0f;
		float final_x_left = 120.0f;

		if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT)) {
			if (IsAreaClicked(237.5, final_y_top, 275, 275, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
				difficulty(0);
				freeMusic();
				next_level(); //easy state
			}

			if (IsAreaClicked(612.5, final_y_top, 275, 275, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
				difficulty(1);
				freeMusic();
				next_level(); //medium state
			}

			if (IsAreaClicked(987.5, final_y_top, 275, 275, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
				difficulty(2);
				freeMusic();
				next_level(); //hard state
			}

			if (IsAreaClicked(1362.5, final_y_top, 275, 275, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
				difficulty(3);
				freeMusic();
				next_level(); //hc state
			}

			if (IsAreaClicked(500, final_y_bottom, 500, 300, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
				freeMusic();
				levelstate = edit;
				CP_Engine_SetNextGameState(Level_editor_select_Init, Level_editor_select_Update, Level_editor_select_Exit); // go to game state
				//CP_Engine_SetNextGameState(Level_editor_Init, Level_editor_Update, Level_editor_Exit); // go to game state
			}

			if (IsAreaClicked(1100, final_y_bottom, 500, 300, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
				freeMusic();
				levelstate = tester;
				CP_Engine_SetNextGameState(Level_editor_select_Init, Level_editor_select_Update, Level_editor_select_Exit); //level editor state
				//CP_Engine_SetNextGameState(Level_Test_Init, Level_Test_Update, Level_Test_Exit);
			}

			if (IsAreaClicked(final_x_left, final_y_left, 100, 100, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
				freeMusic();
				CP_Engine_SetNextGameState(New_Main_Menu_Init, New_Main_Menu_Update, New_Main_Menu_Exit);//back to mainmenu
			}
		}
	}
}

void Level_Menu_Exit(void) {
	
}