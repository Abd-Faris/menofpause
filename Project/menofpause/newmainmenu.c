#include "cprocessing.h"
#include "utils.h"
#include "game.h"
#include "Level_Menu.h"
#include "mainmenu.h"
#include "debugmenu.h"

CP_Font myFont;
CP_Vector button1, button2, button3;

void New_Main_Menu_Init(void){

	myFont = CP_Font_Load("Assets/Exo2-Regular.ttf"); // load font

	CP_Settings_RectMode(CP_POSITION_CENTER); // draws rectangle from its center

	CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER, CP_TEXT_ALIGN_V_BASELINE); // aligns text

	CP_Settings_Stroke(CP_Color_Create(0, 0, 0, 255));

	CP_Settings_TextSize(CP_System_GetWindowWidth() / 20.0f); // text size

	button1 = CP_Vector_Set(CP_System_GetWindowWidth() / 2.0f, CP_System_GetWindowHeight() / 2.0f); // vector of button 1
	button2 = CP_Vector_Set(CP_System_GetWindowWidth() / 2.0f, CP_System_GetWindowHeight() / 2.0f + 300); // vector of button 2
	button3 = CP_Vector_Set(CP_System_GetWindowWidth() / 2.0f, CP_System_GetWindowHeight() / 2.0f - 300); // vector of button 3

}

void New_Main_Menu_Update(void){

	CP_Graphics_ClearBackground(CP_Color_Create(150, 150, 150, 255));
	float dt = CP_System_GetDt();
	static float totalElapsedTime = 0;
	totalElapsedTime += dt;
	float totalSeconds = CP_System_GetSeconds();

	CP_Font_Set(myFont); // sets the font

	CP_Settings_Fill(CP_Color_Create(255, 50, 50, 255));
	CP_Graphics_DrawRect(button3.x, button3.y, 300, 180); // draws button 1 rectangle
	CP_Settings_NoFill();

	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("debug", button3.x, button3.y); // keylock
	CP_Settings_NoFill();

	CP_Settings_Fill(CP_Color_Create(255, 50, 50, 255));
	CP_Graphics_DrawRect(button1.x, button1.y, 300, 180); // draws button 1 rectangle
	CP_Settings_NoFill();

	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("Play", button1.x, button1.y); // write "Play"
	CP_Settings_NoFill();

	//test
	CP_Settings_Fill(CP_Color_Create(255, 50, 50, 255));
	CP_Graphics_DrawRect(button2.x, button2.y, 300, 180); // draws button 1 rectangle
	CP_Settings_NoFill();

	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("Level", button2.x, button2.y); // write "Play"
	CP_Settings_NoFill();

	if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT)) { // when left click
		if (IsAreaClicked(button1.x, button1.y, 300, 180, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
			CP_Engine_SetNextGameState(Main_Menu_Init, Main_Menu_Update, Main_Menu_Exit); // go to main menu state
		}
	}

	if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT)) { // when left click
		if (IsAreaClicked(button2.x, button2.y, 300, 180, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
			CP_Engine_SetNextGameState(Level_Menu_Init, Level_Menu_Update, Level_Menu_Exit); // go to Game Level
		}
	}
	
	if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT)) { // when left click
		if (IsAreaClicked(button3.x, button3.y, 300, 180, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
			CP_Engine_SetNextGameState(debug_Menu_Init, debug_Menu_Update, debug_Exit); // go to Game Level
		}
	}
}

void New_Main_Menu_Exit(void){
	
}