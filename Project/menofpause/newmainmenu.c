#pragma once
// -----------------------------Gloomy's Escape----------------------------- //
// File:	newmainmenu.c
// Authors:	[Men of Pause]
// Brief:	This file contains the main menu and its respective animations
// 
// ------------------------------------------------------------------------- //

// ------INCLUDE FILES------------------------------------------------------ //
#include "cprocessing.h"
#include "control.h"
#include "Levels.h"
#include "credits.h"

// Global Variables
CP_Image mainmenubg, mainmenubutton, mainmenubutton2, gamelogo, playeridle, enemyidle;
CP_Sound menu = NULL;
CP_Font myfont;
int opacity1, opacity2, opacity3, fading;

// ------UTILS-------------------------------------------------------------- //

// ~ Brief:	Able to stop Menu Music from other game states
void freeMusic(void) {
	CP_Sound_Free(menu);
}

// ------INIT,UPDATE,EXIT--------------------------------------------------- //

// ~ Brief:	Loads assets required to display main menu
void New_Main_Menu_Init(void){

	myfont = (CP_Font_Load("Assets/BoldPixels.ttf"));
	CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER, CP_TEXT_ALIGN_V_BASELINE);
	CP_Settings_TextSize(CP_System_GetWindowWidth() / 21.0f);

	CP_Settings_ImageMode(CP_POSITION_CORNER);
	mainmenubg = CP_Image_Load("Assets/graphics/mainmenubg.png");
	mainmenubutton = CP_Image_Load("Assets/graphics/mainmenubutton1.png");
	playeridle = CP_Image_Load("Assets/graphics/player idle.png");
	enemyidle = CP_Image_Load("Assets/graphics/enemy idle.png");
	mainmenubutton2 = CP_Image_Load("Assets/graphics/mainmenubutton2.png");
	gamelogo = CP_Image_Load("Assets/graphics/game logo.png");

	float opacity1 = 0;
	float opacity2 = 0;
	float opacity3 = 0;
	fading = 0;

	//music assets
	menu = CP_Sound_LoadMusic("Assets/music/menu.wav");
	CP_Sound_PlayMusic(menu);
}

// ~ Brief:	Displays assets to main menu after a fade in
void New_Main_Menu_Update(void) {


	//--------DRAW BUTTONS----------//
	// TO REPLACE ALL 255 WITH RESPECTIVE OPACITY
	//only interactable if fade in animation is complete

	CP_Font_Set(myfont);
	CP_Graphics_ClearBackground(CP_Color_Create(0, 0, 0, 255));
	float dt = CP_System_GetDt();

	//to add later
	if (opacity1 < 255) {
		opacity1 += (int)(510 * dt);
		if (opacity1 > 255) opacity1 = 255;
	}




	CP_Image_Draw(mainmenubg, 0.f, 0.f, (float)CP_Image_GetWidth(mainmenubg), (float)CP_Image_GetHeight(mainmenubg), 255);//(int)opacity1); //fade background

	if (opacity1 == 255) {
		if (opacity2 < 255) {
			opacity2 += (int)(300 * dt);
		}
		if (opacity2 > 255) opacity2 = 255;
	}




	CP_Image_DrawAdvanced(playeridle, 130, 250, 130, 130, (int)opacity2, 315); //(int)opacity2
	CP_Image_DrawAdvanced(enemyidle, 1300, 250, 130, 130, (int)opacity2, 45); //fade player and enemies (int)opacity2
	CP_Image_Draw(gamelogo, -220, 80, 2000, 500, (int)opacity2); //(int)opacity2


	if (opacity2 == 255) {
		if (opacity3 < 255) {
			opacity3 += (int)(300 * dt);
		}
		if (opacity3 > 255) opacity3 = 255;
	}



	CP_Image_Draw(mainmenubutton, 120, 630, 350, 130, (int)opacity3);//(int)opacity3

	CP_Settings_Fill(CP_Color_Create(0, 0, 0, (int)opacity3)); //(int)opacity3
	CP_Font_DrawText("PLAY", 295, 715);

	CP_Image_Draw(mainmenubutton, 1120, 630, 350, 130, (int)opacity3); // (int)opacity3)

	CP_Settings_Fill(CP_Color_Create(0, 0, 0, (int)opacity3)); //(int)opacity3
	CP_Font_DrawText("EXIT", 1295, 715);

	CP_Image_Draw(mainmenubutton, 620, 630, 350, 130, (int)opacity3);// (int)opacity3

	CP_Settings_Fill(CP_Color_Create(0, 0, 0, (int)opacity3));//(int)opacity3
	CP_Font_DrawText("CREDITS", 800, 715);

	//---------IMAGE OVERLAY----------//

	if (opacity3 == 255) {

		if (IsAreaClicked(295, 695, 350, 130, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
			CP_Image_Draw(mainmenubutton2, 120, 630, 350, 130, 255);
			CP_Font_DrawText("PLAY", 295, 715);
		}

		if (IsAreaClicked(1295, 695, 350, 130, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
			CP_Image_Draw(mainmenubutton2, 1120, 630, 350, 130, 255);
			CP_Font_DrawText("EXIT", 1295, 715);
		}

		if (IsAreaClicked(795, 695, 350, 130, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
			CP_Image_Draw(mainmenubutton2, 620, 630, 350, 130, 255);
			CP_Font_DrawText("CREDITS", 800, 715);
		}
	}

	if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT)) {
		if (IsAreaClicked(1295, 695, 350, 130, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
			CP_Engine_Terminate();//exits
		}
	}

	if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT)) {
		if (IsAreaClicked(795, 695, 350, 130, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
			CP_Engine_SetNextGameState(credits_Init, credits_Update, credits_Exit); // go to credit
		}
	}
	//--------BUTTON PRESS----------//
	//only interactable if fade in animation is complete
	//FADE OUT MENU
	if (fading == 0) {
		if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT)) {
			if (IsAreaClicked(295, 695, 350, 130, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
				fading = 1;
			}
		}


		if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT)) {
			if (IsAreaClicked(1295, 695, 350, 130, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
				CP_Engine_Terminate();//exits
			}
		}

		if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT)) {
			if (IsAreaClicked(795, 695, 350, 130, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
				CP_Engine_SetNextGameState(credits_Init, credits_Update, credits_Exit); // go to credit
				fading = 1;
			}
		}
	}

	// FADING ANIMATION
	if (fading == 1) {
		opacity2 -= (int)(600 * dt);
		opacity3 -= (int)(600 * dt);
		if (opacity2 < 0.0f) {
			opacity2 = 0;
		}
		if (opacity3 < 0.0) {
			opacity3 = 0;
		}

		if (opacity2 <= 0.0f && opacity3 <= 0.0f) {
			fading = 0;

			CP_Engine_SetNextGameState(Level_master_Init, Level_master_Update, Level_master_Exit);
		} // go to level
	}
}

// ~ Brief:	Frees Images abd Music
void New_Main_Menu_Exit(void){
	CP_Image_Free(mainmenubg);
	freeMusic();
}