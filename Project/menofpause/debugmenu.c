#include "cprocessing.h"
#include "utils.h"
#include "game.h"
#include "newmainmenu.h"
#include "keylock.h"

CP_Font myFont;
CP_Vector button1, button2, button3;
CP_Sound goofyahh = NULL;

void debug_Menu_Init(void)
{
	myFont = CP_Font_Load("Assets/Exo2-Regular.ttf"); // load font

	CP_Settings_RectMode(CP_POSITION_CENTER); // draws rectangle from its center

	CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER, CP_TEXT_ALIGN_V_BASELINE); // aligns text

	CP_Settings_TextSize(CP_System_GetWindowWidth() / 20.0f); // text size

	button1 = CP_Vector_Set(CP_System_GetWindowWidth() / 2.0f, CP_System_GetWindowHeight() / 2.0f - 300); // vector of button 1
	button2 = CP_Vector_Set(CP_System_GetWindowWidth() / 2.0f, CP_System_GetWindowHeight() / 2.0f + 300); // vector of button 2
	button3 = CP_Vector_Set(CP_System_GetWindowWidth() / 2.0f, CP_System_GetWindowHeight() / 2.0f); // vector of button 2
	goofyahh = CP_Sound_LoadMusic("Assets/goofyahh.wav");
	CP_Sound_PlayMusic(goofyahh);
}

void debug_Menu_Update(void)
{
	CP_Graphics_ClearBackground(CP_Color_Create(150, 150, 150, 255)); // makes background grey

	CP_Font_Set(myFont); // sets the font

	
	CP_Settings_Fill(CP_Color_Create(255, 50, 50, 255));
	CP_Graphics_DrawRect(button1.x, button1.y, 300, 180); // draws button 1 rectangle
	CP_Settings_NoFill();

	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("keylock", button1.x, button1.y); // keylock
	CP_Settings_NoFill();

	if (IsAreaClicked(button1.x, button1.y, 300, 180, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) { // play solo proj 3
		CP_Settings_Fill(CP_Color_Create(50, 255, 50, 255));
		CP_Graphics_DrawRect(button1.x, button1.y, 300, 180); // draws button 1 rectangle
		CP_Settings_NoFill();

		CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
		CP_Font_DrawText("keylock", button1.x, button1.y); // keylock
		CP_Settings_NoFill();; // go to game state
	}

	CP_Settings_Fill(CP_Color_Create(255, 50, 50, 255));
	CP_Graphics_DrawRect(button2.x, button2.y, 300, 180); // draws button 2 rectangle
	CP_Settings_NoFill();

	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("", button2.x, button2.y); // write "Exit"
	CP_Settings_NoFill();

	CP_Settings_Fill(CP_Color_Create(255, 50, 50, 255));
	CP_Graphics_DrawRect(button3.x, button3.y, 400, 180); // draws button 3 rectangle
	CP_Settings_NoFill();

	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("back", button3.x, button3.y); // write "New Main Menu"
	CP_Settings_NoFill();
	

	if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT)) { // when left click
		if (IsAreaClicked(button1.x, button1.y, 300, 180, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) { // play solo proj 3
			CP_Engine_SetNextGameState(Key_Init, Key_Update, Key_Exit); // go to game state
		}
		else if (IsAreaClicked(button2.x, button2.y, 300, 180, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) { // exit
			CP_Engine_Terminate(); // terminate program
		}
		else if (IsAreaClicked(button3.x, button3.y, 300, 180, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) { // new game menu
			CP_Engine_SetNextGameState(New_Main_Menu_Init, New_Main_Menu_Update, New_Main_Menu_Exit); // go to game state
		}
	}
}

void debug_Exit(void)
{
	CP_Font_Free(myFont); // free font from memory
	CP_Sound_Free(goofyahh);
}