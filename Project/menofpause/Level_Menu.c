#include "cprocessing.h"
#include "utils.h"
#include "Levels.h" //all level declarations
#include "newmainmenu.h" //freeMusic()

CP_Font myfont;
CP_Vector ebutton, mbutton, hbutton, hcbutton, leveltbutton, levelebutton;
CP_Image levelmenubg, levelbutton1, levelbutton2, levelbutton3, levelbutton4;


void Level_Menu_Init(void)

{
	CP_Settings_ImageMode(CP_POSITION_CENTER);
	levelmenubg = CP_Image_Load("Assets/graphics/walltexture.png");
	levelbutton1 = CP_Image_Load("Assets/graphics/levelmenubutton1.png");
	levelbutton2 = CP_Image_Load("Assets/graphics/levelmenubutton2.png");
	levelbutton3 = CP_Image_Load("Assets/graphics/levelmenubutton3.png");
	levelbutton4 = CP_Image_Load("Assets/graphics/levelmenubutton4.png");


	myfont = (CP_Font_Load("Assets/BoldPixels.ttf"));

	CP_Settings_Stroke(CP_Color_Create(0, 0, 0, 255));

	CP_Settings_RectMode(CP_POSITION_CENTER); // draws rectangle from its center

	CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER, CP_TEXT_ALIGN_V_BASELINE); // aligns text

	CP_Settings_TextSize(CP_System_GetWindowWidth() / 25.0f); // text size

	ebutton = CP_Vector_Set(237.5, 230);
	mbutton = CP_Vector_Set(612.5, 230);
	hbutton = CP_Vector_Set(987.5, 230);
	hcbutton = CP_Vector_Set(1362.5, 230);
	levelebutton = CP_Vector_Set(450, 650);
	leveltbutton = CP_Vector_Set(1150, 650);

}

void Level_Menu_Update(void)
{
	CP_Image_Draw(levelmenubg, 800, 450, CP_Image_GetWidth(levelmenubg), CP_Image_GetHeight(levelmenubg), 255);

	CP_Font_Set(myfont);// sets the font
	
	//new buttons

	CP_Image_Draw(levelbutton1, 237.5, 230, 300, 300, 255); //easybutton

	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("Easy", ebutton.x, ebutton.y);
	CP_Settings_NoFill();

	CP_Image_Draw(levelbutton1, 612.5, 230, 300, 300, 255); //mediumbutton

	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("Medium", mbutton.x, mbutton.y);
	CP_Settings_NoFill();

	CP_Image_Draw(levelbutton1, 987.5, 230, 300, 300, 255); //hardbutton

	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("Hard", hbutton.x, hbutton.y);
	CP_Settings_NoFill();

	CP_Image_Draw(levelbutton1, 1362.5, 230, 300, 300, 255); //hcbutton

	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("Hardcore", hcbutton.x, hcbutton.y);
	CP_Settings_NoFill();

	CP_Image_Draw(levelbutton3, 450, 650, 500, 300, 255); //testbutton

	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("Level Editor",levelebutton.x, levelebutton.y);
	CP_Settings_NoFill();

	CP_Image_Draw(levelbutton3, 1150, 650, 500, 300, 255); //editbutton

	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("Level Testor", leveltbutton.x, leveltbutton.y);
	CP_Settings_NoFill();

	//print deathcount
	death_count();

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
