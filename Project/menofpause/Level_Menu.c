#include "cprocessing.h"
#include "utils.h"
#include "Levels.h" //all level declarations
#include "newmainmenu.h" //freeMusic()

CP_Font myfont;
CP_Image levelmenubg, levelbutton1, levelbutton2, levelbutton3, levelbutton4, greenbutton1, greenbutton2;


void Level_Menu_Init(void) {

	CP_Settings_ImageMode(CP_POSITION_CENTER); 
	levelmenubg = CP_Image_Load("Assets/graphics/mainmenubg.png");
	levelbutton1 = CP_Image_Load("Assets/graphics/levelmenubutton1.png");
	levelbutton2 = CP_Image_Load("Assets/graphics/levelmenubutton2.png");
	levelbutton3 = CP_Image_Load("Assets/graphics/levelmenubutton3.png");
	levelbutton4 = CP_Image_Load("Assets/graphics/levelmenubutton4.png");

	myfont = (CP_Font_Load("Assets/BoldPixels.ttf"));

	CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER, CP_TEXT_ALIGN_V_BASELINE); // aligns text

	CP_Settings_TextSize(CP_System_GetWindowWidth() / 40.0f); // text size
}

void Level_Menu_Update(void) {

	CP_Image_Draw(levelmenubg, 800, 450, CP_Image_GetWidth(levelmenubg), CP_Image_GetHeight(levelmenubg), 255); //draws background

	CP_Font_Set(myfont);// sets the font

	//---------DRAW BUTTONS-----------//

	CP_Image_Draw(levelbutton1, 237.5, 230, 300, 300, 255); //easybutton

	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("EASY", 237.5, 240);

	CP_Image_Draw(levelbutton1, 612.5, 230, 300, 300, 255); //mediumbutton

	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("MEDIUM", 612.5, 240);

	CP_Image_Draw(levelbutton1, 987.5, 230, 300, 300, 255); //hardbutton

	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("HARD", 987.5, 240);

	CP_Image_Draw(levelbutton1, 1362.5, 230, 300, 300, 255); //hcbutton

	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("HARD", 1362.5, 220);
	CP_Font_DrawText("CORE", 1362.5, 270);

	CP_Image_Draw(levelbutton3, 500, 650, 500, 300, 255); //testbutton

	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("LEVEL EDITOR", 500, 660);

	CP_Image_Draw(levelbutton3, 1100, 650, 500, 300, 255); //editbutton

	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("LEVEL TESTER", 1100, 660);

	//--------IMAGE OVERLAY-----------//
	

	if (IsAreaClicked(237.5, 230, 300, 300, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
		CP_Image_Draw(levelbutton2, 237.5, 230, 300, 300, 255);
		CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
		CP_Font_DrawText("Speed: Slow", 237.5, 150);
		CP_Font_DrawText("Lives:", 237.5, 210);
		CP_Font_DrawText("Time:", 237.5, 270);
	}






	//---------BUTTON PRESS----------//

	if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT)) { // when left click
		if (IsAreaClicked(237.5, 230, 275, 275, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
			difficulty(0);
			freeMusic();
			next_level(); //easy state
		}

		if (IsAreaClicked(612.5, 230, 275, 275, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
			difficulty(1);
			freeMusic();
			next_level(); //medium state
		}

		if (IsAreaClicked(987.5, 230, 275, 275, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
			difficulty(2);
			freeMusic();
			next_level(); //hard state
		}

		if (IsAreaClicked(1362.5, 230, 275, 275, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
			difficulty(3);
			freeMusic();
			next_level(); //hc state
		}

		if (IsAreaClicked(500, 650, 500, 300, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
			freeMusic();
			CP_Engine_SetNextGameState(Level_Test_Init, Level_Test_Update, Level_Test_Exit); //level editor state
		}

		if (IsAreaClicked(1100, 650, 500, 300, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
			freeMusic();
			CP_Engine_SetNextGameState(Level_editor_Init, Level_editor_Update, Level_editor_Exit);//level testor state
		}
	}
	if (CP_Input_KeyTriggered(KEY_Q)) {
		CP_Engine_SetNextGameState(New_Main_Menu_Init, New_Main_Menu_Update, New_Main_Menu_Exit);
	}
}

void Level_Menu_Exit(void){
}
