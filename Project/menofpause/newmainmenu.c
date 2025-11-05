#include "cprocessing.h"
#include "utils.h"
#include "Levels.h"
#include "mainmenu.h"
#include "debugmenu.h"

CP_Image mainmenubg, playbutton, exitbutton, creditbutton, playbutton2, exitbutton2, creditbutton2, gamelogo;
CP_Sound menu = NULL;

//frees music
void freeMusic(void) {
	CP_Sound_Free(menu);
}

void New_Main_Menu_Init(void){

	
	mainmenubg = CP_Image_Load("Assets/graphics/walltexture.png");
	playbutton = CP_Image_Load("Assets/graphics/play button_1.png");
	exitbutton = CP_Image_Load("Assets/graphics/exit_1.png");
	creditbutton = CP_Image_Load("Assets/graphics/credits_1.png");
	playbutton2 = CP_Image_Load("Assets/graphics/play button_2.png");
	exitbutton2 = CP_Image_Load("Assets/graphics/exit_2.png");
	creditbutton2 = CP_Image_Load("Assets/graphics/credits_2.png");
	gamelogo = CP_Image_Load("Assets/graphics/game logo.png");


	//music assets
	menu = CP_Sound_LoadMusic("Assets/music/menu.wav");
	CP_Sound_PlayMusic(menu);
}

void New_Main_Menu_Update(void){

	CP_Settings_ImageMode(CP_POSITION_CORNER);
	CP_Graphics_ClearBackground(CP_Color_Create(150, 150, 150, 255));
	CP_Image_Draw(mainmenubg, 0.f, 0.f, CP_Image_GetWidth(mainmenubg), CP_Image_GetHeight(mainmenubg), 255);
	CP_Image_Draw(gamelogo, -200, 80, 2000, 500, 255);
	CP_Image_Draw(playbutton, 120, 630, 350, 130, 255);
	CP_Image_Draw(exitbutton, 1120, 630, 350, 130, 255);
	CP_Image_Draw(creditbutton, 620, 630, 350, 130, 255);

	if (IsAreaClicked(295, 665, 350, 130, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) { 
		CP_Image_Draw(playbutton2, 120, 630, 350, 130, 255);
	}
	if (IsAreaClicked(1315, 665, 350, 130, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
		CP_Image_Draw(exitbutton2, 1120, 630, 350, 130, 255);
	}
	if (IsAreaClicked(815, 665, 350, 130, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
		CP_Image_Draw(creditbutton2, 620, 630, 350, 130, 255);
	}
	
	if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT)) { // when left click
		if (IsAreaClicked(295, 665, 350, 130, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
			CP_Engine_SetNextGameState(Level_Menu_Init, Level_Menu_Update, Level_Menu_Exit); // go to level
		}
	}

	if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT)) { // when left click
		if (IsAreaClicked(1315, 665, 350, 130, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
			CP_Engine_Terminate(); //exits
		}
	}
	
	if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT)) { // when left click
		if (IsAreaClicked(815, 665, 350, 130, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
			CP_Engine_SetNextGameState(debug_Menu_Init, debug_Menu_Update, debug_Exit); // go to debug
		}
	}


}

void New_Main_Menu_Exit(void){
	CP_Image_Free(mainmenubg);
}