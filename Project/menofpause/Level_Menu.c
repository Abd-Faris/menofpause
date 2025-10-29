#include "cprocessing.h"
#include "utils.h"
#include "Levels.h" //all level declarations

CP_Font myFont;
CP_Vector button1, button2, button3, button4, button5, button6;

void Level_Menu_Init(void)
{
	myFont = CP_Font_Load("Assets/Exo2-Regular.ttf"); // load font

	CP_Settings_Stroke(CP_Color_Create(0, 0, 0, 255));

	CP_Settings_RectMode(CP_POSITION_CENTER); // draws rectangle from its center

	CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER, CP_TEXT_ALIGN_V_BASELINE); // aligns text

	CP_Settings_TextSize(CP_System_GetWindowWidth() / 20.0f); // text size

	button1 = CP_Vector_Set(CP_System_GetWindowWidth() * 0.25, CP_System_GetWindowHeight() * 0.5); // vector of button 1
	button2 = CP_Vector_Set(CP_System_GetWindowWidth() * 0.5, CP_System_GetWindowHeight() * 0.5); // vector of button 2
	button3 = CP_Vector_Set(CP_System_GetWindowWidth() * 0.75f, CP_System_GetWindowHeight() * 0.5); // vector of button 2
	button4 = CP_Vector_Set(CP_System_GetWindowWidth() * 0.25f, CP_System_GetWindowHeight() * 0.75); // vector of button 2
	button5 = CP_Vector_Set(CP_System_GetWindowWidth() * 0.75f, CP_System_GetWindowHeight() * 0.75); // vector of button 2
	button6 = CP_Vector_Set(CP_System_GetWindowWidth() * 0.5f, CP_System_GetWindowHeight() * 0.75); // vector of button 2
}

void Level_Menu_Update(void)
{
	CP_Graphics_ClearBackground(CP_Color_Create(150, 150, 150, 255)); // makes background grey

	CP_Font_Set(myFont); // sets the font

	CP_Settings_Fill(CP_Color_Create(255, 50, 50, 255));
	CP_Graphics_DrawRect(button1.x, button1.y, 300, 180); // draws button 1 rectangle
	CP_Settings_NoFill();

	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("Level 1", button1.x, button1.y); // write "Play"
	CP_Settings_NoFill();

	CP_Settings_Fill(CP_Color_Create(255, 50, 50, 255));
	CP_Graphics_DrawRect(button2.x, button2.y, 300, 180); // draws button 1 rectangle
	CP_Settings_NoFill();

	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("Level 2", button2.x, button2.y); // write "Play"
	CP_Settings_NoFill();

	CP_Settings_Fill(CP_Color_Create(255, 50, 50, 255));
	CP_Graphics_DrawRect(button3.x, button3.y, 300, 180); // draws button 1 rectangle
	CP_Settings_NoFill();

	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("Level 3", button3.x, button3.y); // write "Play"
	CP_Settings_NoFill();

	CP_Settings_Fill(CP_Color_Create(255, 50, 50, 255));
	CP_Graphics_DrawRect(button4.x, button4.y, 300, 180); // draws button 1 rectangle
	CP_Settings_NoFill();

	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("Level Test", button4.x, button4.y); // write "Play"
	CP_Settings_NoFill();

	CP_Settings_Fill(CP_Color_Create(255, 50, 50, 255));
	CP_Graphics_DrawRect(button5.x, button5.y, 300, 180); // draws button 1 rectangle
	CP_Settings_NoFill();

	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("Level edit", button5.x, button5.y); // write "Play"
	CP_Settings_NoFill();


	CP_Settings_Fill(CP_Color_Create(255, 50, 50, 255));
	CP_Graphics_DrawRect(button6.x, button6.y, 300, 180); // draws button 1 rectangle
	CP_Settings_NoFill();

	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("start game", button6.x, button6.y); // write "Play"
	CP_Settings_NoFill();

	if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT)) { // when left click
		if (IsAreaClicked(button1.x, button1.y, 300, 180, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) { // play solo proj 3
			CP_Engine_SetNextGameState(Level_1_Init, Level_1_Update, Level_1_Exit); // go to game state
		}

		if (IsAreaClicked(button2.x, button2.y, 300, 180, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) { // play solo proj 3
			CP_Engine_SetNextGameState(Level_2_Init, Level_2_Update, Level_2_Exit); // go to game state
		}

		if (IsAreaClicked(button3.x, button3.y, 300, 180, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) { // play solo proj 3
			CP_Engine_SetNextGameState(Level_3_Init, Level_3_Update, Level_3_Exit); // go to game state
		}

		if (IsAreaClicked(button4.x, button4.y, 300, 180, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) { // play solo proj 3
			CP_Engine_SetNextGameState(Level_Test_Init, Level_Test_Update, Level_Test_Exit); // go to game state
		}

		if (IsAreaClicked(button5.x, button5.y, 300, 180, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) { // play solo proj 3
			CP_Engine_SetNextGameState(Level_editor_Init, Level_editor_Update, Level_editor_Exit); // go to game state
		}
		if (IsAreaClicked(button6.x, button6.y, 300, 180, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) { // play solo proj 3
			CP_Engine_SetNextGameState(Level_editor_Init, Level_editor_Update, Level_editor_Exit); // go to game state
		}
	}
}

void Level_Menu_Exit(void){}
