// ---------------------------- - Gloomy's Escape----------------------------- //
// File:	logo.c
// Authors:	[Men of Pause]
// Brief:	This file displays the digipen logo, before going into the main
//			menu.
// 
// ------------------------------------------------------------------------- //

// ------INCLUDE FILES------------------------------------------------------ //
#include "cprocessing.h"
#include "newmainmenu.h"

// Global Variables
CP_Image digipen, mainmenubg, mainmenu;
int opacity;

// ------UTILS-------------------------------------------------------------- //

// ~ Brief: Loads assets required to display logo and menu
void logo_init(void) {
	mainmenu = CP_Image_Load("Assets/graphics/mainmenubg.png");
	digipen = CP_Image_Load("Assets/DigiPen_Singapore_WEB_RED.png");// digipen logo
	CP_Settings_ImageMode(CP_POSITION_CORNER);
	CP_Settings_ImageWrapMode(CP_IMAGE_WRAP_CLAMP);
	mainmenubg = CP_Image_Load("Assets/graphics/losebg.png");
	opacity = 255;// opacity of logo
}
// ~ Brief: display logo and menu, fade out after 5 seconds
void logo_update(void) {
	CP_Image_Draw(mainmenu, 0.f, 0.f, (float)CP_Image_GetWidth(mainmenubg), (float)CP_Image_GetHeight(mainmenubg), 255);
	CP_Image_Draw(mainmenubg, 0.f, 0.f, (float)CP_Image_GetWidth(mainmenubg), (float)CP_Image_GetHeight(mainmenubg), opacity); // background
	float dt = CP_System_GetDt();// get dt
	float totalSeconds = CP_System_GetSeconds();// get how many seconds has pass

	CP_Image_Draw(digipen, CP_System_GetWindowWidth() / 40.0f, CP_System_GetWindowHeight() / 4.5f, (float)CP_Image_GetWidth(digipen), (float)CP_Image_GetHeight(digipen), opacity); // draw logo

	if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT)) {
		CP_Engine_SetNextGameState(New_Main_Menu_Init, New_Main_Menu_Update, New_Main_Menu_Exit);
	}

	if (totalSeconds >= 5) { // after 5 sec
		if (opacity > 0) {
			opacity -= (int)(600 * dt); // reduce opacity to 0 to create fade out
		}
		if (opacity <= -1) {
			CP_Engine_SetNextGameState(New_Main_Menu_Init, New_Main_Menu_Update, New_Main_Menu_Exit); // when opacity = 0, go to main menu
		}

	}
}
// ~ Brief: Loads assets required to display logo and menu
void logo_exit(void) {
	CP_Image_Free(digipen);
}