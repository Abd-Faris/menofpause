#include "cprocessing.h"
#include "utils.h"
#include "Levels.h" //all level declarations
#include "newmainmenu.h" //freeMusic()

CP_Font myfont;
CP_Image levelmenubg, levelbutton1, levelbutton2, levelbutton3, levelbutton4, backbutton1, backbutton2;
//int opacity1, opacity2;

void Level_Menu_Init(void) {

	CP_Settings_ImageMode(CP_POSITION_CENTER); 
	levelmenubg = CP_Image_Load("Assets/graphics/mainmenubg.png");
	levelbutton1 = CP_Image_Load("Assets/graphics/levelmenubutton1.png");
	levelbutton2 = CP_Image_Load("Assets/graphics/levelmenubutton2.png");
	levelbutton3 = CP_Image_Load("Assets/graphics/levelmenubutton3.png");
	levelbutton4 = CP_Image_Load("Assets/graphics/levelmenubutton4.png");
	backbutton1 = CP_Image_Load("Assets/graphics/backbutton1.png");
	backbutton2 = CP_Image_Load("Assets/graphics/backbutton2.png");

	myfont = (CP_Font_Load("Assets/BoldPixels.ttf"));

	CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER, CP_TEXT_ALIGN_V_BASELINE); // aligns text

	CP_Settings_TextSize(35.0f);

	//float opacity1 = 255;
	//float opacity2 = 0;
}

void Level_Menu_Update(void) {

	float dt = CP_System_GetDt();

	CP_Image_Draw(levelmenubg, 800, 450, CP_Image_GetWidth(levelmenubg), CP_Image_GetHeight(levelmenubg), 255); //draws background

	CP_Font_Set(myfont);// sets the font


	//---------DRAW BUTTONS-----------//

	/*if (opacity1 == 255) {
		if (opacity2 < 255) {
			opacity2 += 350 * dt;
		}
		if (opacity2 > 255) {
			opacity2 = 255;
		}
	}
	*/
	
	CP_Image_Draw(levelbutton1, 237.5, 230, 300, 300, 255); //easybutton

	CP_Settings_Fill(CP_Color_Create(0, 139, 0, 255));
	CP_Font_DrawText("EASY", 237.5, 240);

	CP_Image_Draw(levelbutton1, 612.5, 230, 300, 300, 255); //mediumbutton

	CP_Settings_Fill(CP_Color_Create(139, 128, 0, 255));
	CP_Font_DrawText("MEDIUM", 612.5, 240);

	CP_Image_Draw(levelbutton1, 987.5, 230, 300, 300, 255); //hardbutton

	CP_Settings_Fill(CP_Color_Create(255, 0, 0, 255));
	CP_Font_DrawText("HARD", 987.5, 240);

	CP_Image_Draw(levelbutton1, 1362.5, 230, 300, 300, 255); //hcbutton

	CP_Settings_Fill(CP_Color_Create(139, 0, 0, 255));
	CP_Font_DrawText("HARD", 1362.5, 220);
	CP_Font_DrawText("CORE", 1362.5, 270);

	CP_Image_Draw(levelbutton3, 500, 650, 500, 300, 255); //testbutton

	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("LEVEL TESTOR", 500, 660);

	CP_Image_Draw(levelbutton3, 1100, 650, 500, 300, 255); //editbutton

	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("LEVEL EDITOR", 1100, 660);

	CP_Image_Draw(backbutton1, 120, 750, 100, 100, 255); //backbutton


	//--------IMAGE OVERLAY-----------//


	if (IsAreaClicked(237.5, 230, 300, 300, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
		CP_Image_Draw(levelbutton2, 237.5, 230, 300, 300, 255);
		CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
		CP_Font_DrawText("Speed: Slow", 237.5, 175);
		CP_Font_DrawText("Infinite lives", 237.5, 235);
		CP_Font_DrawText("No time limit", 237.5, 295);
	}

	if (IsAreaClicked(612.5, 230, 300, 300, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
		CP_Image_Draw(levelbutton2, 612.5, 230, 300, 300, 255);
		CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
		CP_Font_DrawText("Speed: Fast", 612.5, 175);
		CP_Font_DrawText("Infinite lives", 612.5, 235);
		CP_Font_DrawText("No time limit", 612.5, 295);
	}

	if (IsAreaClicked(987.5, 230, 300, 300, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
		CP_Image_Draw(levelbutton2, 987.5, 230, 300, 300, 255);
		CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
		CP_Font_DrawText("Speed: Fast", 987.5, 175);
		CP_Font_DrawText("Lives: 10", 987.5, 235);
		CP_Font_DrawText("Time: 10 mins", 987.5, 295);
	}

	if (IsAreaClicked(1362.5, 230, 300, 300, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
		CP_Image_Draw(levelbutton2, 1362.5, 230, 300, 300, 255);
		CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
		CP_Font_DrawText("Speed: Fast", 1362.5, 175);
		CP_Font_DrawText("Lives: 1", 1362.5, 235);
		CP_Font_DrawText("Time: 15 mins", 1362.5, 295);
	}

	if (IsAreaClicked(500, 650, 500, 300, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
		CP_Image_Draw(levelbutton4, 500, 650, 500, 300, 255);
		CP_Font_DrawText("LEVEL TESTOR", 500, 660);
	}

	if (IsAreaClicked(1100, 650, 500, 300, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
		CP_Image_Draw(levelbutton4, 1100, 650, 500, 300, 255);
		CP_Font_DrawText("LEVEL EDITOR", 1100, 660);
	}

	if (IsAreaClicked(120, 750, 100, 100, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
		CP_Image_Draw(backbutton2, 120, 750, 100, 100, 255);
	}


	//---------BUTTON PRESS----------//


	if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT)) {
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

		if (IsAreaClicked(120, 750, 100, 100, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
			freeMusic();
			CP_Engine_SetNextGameState(New_Main_Menu_Init, New_Main_Menu_Update, New_Main_Menu_Exit);//back to mainmenu
		}
	}
}

void Level_Menu_Exit(void){
}
