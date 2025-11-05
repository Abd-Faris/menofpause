#include "cprocessing.h"
#include "utils.h"
#include "Levels.h" //all level declarations
#include "newmainmenu.h" //freeMusic()

CP_Font myFont;
//CP_Vector button1, button2, button3, button4, button5, button6;
CP_Vector ebutton, mbutton, hbutton, hcbutton, leveltbutton, levelebutton;
CP_Image levelmenubg;


void Level_Menu_Init(void)
{
	myFont = CP_Font_Load("Assets/Exo2-Regular.ttf"); // load font

	CP_Settings_Stroke(CP_Color_Create(0, 0, 0, 255));

	CP_Settings_RectMode(CP_POSITION_CENTER); // draws rectangle from its center

	CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER, CP_TEXT_ALIGN_V_BASELINE); // aligns text

	CP_Settings_TextSize(CP_System_GetWindowWidth() / 25.0f); // text size

	//button1 = CP_Vector_Set(CP_System_GetWindowWidth() * 0.25, CP_System_GetWindowHeight() * 0.5); // vector of button 1
	//button2 = CP_Vector_Set(CP_System_GetWindowWidth() * 0.5, CP_System_GetWindowHeight() * 0.5); // vector of button 2
	//button3 = CP_Vector_Set(CP_System_GetWindowWidth() * 0.75f, CP_System_GetWindowHeight() * 0.5); // vector of button 2
	//button4 = CP_Vector_Set(CP_System_GetWindowWidth() * 0.25f, CP_System_GetWindowHeight() * 0.75); // vector of button 2
	//button5 = CP_Vector_Set(CP_System_GetWindowWidth() * 0.75f, CP_System_GetWindowHeight() * 0.75); // vector of button 2

	ebutton = CP_Vector_Set(237.5, 230);
	mbutton = CP_Vector_Set(612.5, 230);
	hbutton = CP_Vector_Set(987.5, 230);
	hcbutton = CP_Vector_Set(1362.5, 230);
	levelebutton = CP_Vector_Set(450, 650);
	leveltbutton = CP_Vector_Set(1150, 650);

}

void Level_Menu_Update(void)
{
	CP_Graphics_ClearBackground(CP_Color_Create(150, 150, 150, 255)); // makes background grey

	CP_Font_Set(myFont); // sets the font

	/*CP_Settings_Fill(CP_Color_Create(255, 50, 50, 255));
	CP_Graphics_DrawRect(button1.x, button1.y, 300, 180); // draws button 1 rectangle
	CP_Settings_NoFill();

	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("Level 1", button1.x, button1.y); // write "Level 1"
	CP_Settings_NoFill();

	CP_Settings_Fill(CP_Color_Create(255, 50, 50, 255));
	CP_Graphics_DrawRect(button2.x, button2.y, 300, 180); // draws button 2 rectangle
	CP_Settings_NoFill();

	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("Level 2", button2.x, button2.y); // write "Level 2"
	CP_Settings_NoFill();

	CP_Settings_Fill(CP_Color_Create(255, 50, 50, 255));
	CP_Graphics_DrawRect(button3.x, button3.y, 300, 180); // draws button 3 rectangle
	CP_Settings_NoFill();

	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("Level 3", button3.x, button3.y); // write "Level 3"
	CP_Settings_NoFill();

	CP_Settings_Fill(CP_Color_Create(255, 50, 50, 255));
	CP_Graphics_DrawRect(button4.x, button4.y, 300, 180); // draws button 4 rectangle
	CP_Settings_NoFill();

	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("Level Test", button4.x, button4.y); // write "Level Test"
	CP_Settings_NoFill();

	CP_Settings_Fill(CP_Color_Create(255, 50, 50, 255));
	CP_Graphics_DrawRect(button5.x, button5.y, 300, 180); // draws button 5 rectangle
	CP_Settings_NoFill();

	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("Level edit", button5.x, button5.y); // write "Level edit"
	CP_Settings_NoFill();
	*/

	//new buttons

	CP_Settings_Fill(CP_Color_Create(255, 50, 50, 255));
	CP_Graphics_DrawRect(ebutton.x, ebutton.y, 275, 275); //easy button
	CP_Settings_NoFill();

	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("Easy", ebutton.x, ebutton.y);
	CP_Settings_NoFill();

	CP_Settings_Fill(CP_Color_Create(255, 50, 50, 255));
	CP_Graphics_DrawRect(mbutton.x, mbutton.y, 275, 275); //medium button
	CP_Settings_NoFill();

	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("Medium", mbutton.x, mbutton.y);
	CP_Settings_NoFill();

	CP_Settings_Fill(CP_Color_Create(255, 50, 50, 255));
	CP_Graphics_DrawRect(hbutton.x, hbutton.y, 275, 275); //hard button
	CP_Settings_NoFill();

	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("Hard", hbutton.x, hbutton.y);
	CP_Settings_NoFill();

	CP_Settings_Fill(CP_Color_Create(255, 50, 50, 255));
	CP_Graphics_DrawRect(hcbutton.x, hcbutton.y, 275, 275); //hc button
	CP_Settings_NoFill();

	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("Hardcore", hcbutton.x, hcbutton.y);
	CP_Settings_NoFill();

	CP_Settings_Fill(CP_Color_Create(255, 50, 50, 255));
	CP_Graphics_DrawRect(levelebutton.x, levelebutton.y, 400, 300); //level edit button
	CP_Settings_NoFill();

	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("Level Editor",levelebutton.x, levelebutton.y);
	CP_Settings_NoFill();

	CP_Settings_Fill(CP_Color_Create(255, 50, 50, 255));
	CP_Graphics_DrawRect(leveltbutton.x, leveltbutton.y, 400, 300); //level test button
	CP_Settings_NoFill();

	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("Level Testor", leveltbutton.x, leveltbutton.y);
	CP_Settings_NoFill();



	if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT)) { // when left click
		if (IsAreaClicked(ebutton.x, ebutton.y, 275, 275, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) { 
			difficulty(0);
			freeMusic();
			next_level(); // go to game state
		}

		if (IsAreaClicked(mbutton.x, mbutton.y, 275, 275, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) { 
			difficulty(1);
			freeMusic();
			next_level(); // go to game state
		}

		if (IsAreaClicked(hbutton.x, hbutton.y, 275, 275, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) { 
			difficulty(2);
			freeMusic();
			next_level(); // go to game state
		}

		if (IsAreaClicked(hcbutton.x, hcbutton.y, 275, 275, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
			difficulty(3);
			freeMusic();
			next_level(); // go to game state
		}

		if (IsAreaClicked(leveltbutton.x, leveltbutton.y, 400, 300, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
			freeMusic();
			CP_Engine_SetNextGameState(Level_Test_Init, Level_Test_Update, Level_Test_Exit); // go to game state
		}

		if (IsAreaClicked(levelebutton.x, levelebutton.y, 400, 300, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
			freeMusic();
			CP_Engine_SetNextGameState(Level_editor_Init, Level_editor_Update, Level_editor_Exit); // go to game state
		}
	}
	if (CP_Input_KeyTriggered(KEY_Q)) {
		CP_Engine_SetNextGameState(New_Main_Menu_Init, New_Main_Menu_Update, New_Main_Menu_Exit);
	}
}

void Level_Menu_Exit(void){
}
