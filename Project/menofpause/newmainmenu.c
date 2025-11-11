#include "cprocessing.h"
#include "utils.h"
#include "Levels.h"
#include "mainmenu.h"
#include "debugmenu.h"

CP_Image mainmenubg, mainmenubutton, mainmenubutton2, gamelogo, playeridle, enemyidle;
CP_Sound menu = NULL;
CP_Font myfont;
int opacity, opacity2, opacity3;

//frees music
void freeMusic(void) {
	CP_Sound_Free(menu);
}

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

	static float opacity = 0;
	static float opacity2 = 0;
	static float opacity3 = 0;

	//music assets
	menu = CP_Sound_LoadMusic("Assets/music/menu.wav");
	CP_Sound_PlayMusic(menu);
}

void New_Main_Menu_Update(void) {


	//--------DRAW BUTTONS----------//

	CP_Font_Set(myfont);
	CP_Graphics_ClearBackground(CP_Color_Create(0, 0, 0, 255));
	float dt = CP_System_GetDt();

	//to add later
	/*if (opacity < 255) {
		opacity += 510 * dt;
		if (opacity > 255) opacity = 255;
	}
	*/

	CP_Image_Draw(mainmenubg, 0.f, 0.f, CP_Image_GetWidth(mainmenubg), CP_Image_GetHeight(mainmenubg), 255);//(int)opacity); //fade background

	/*if (opacity == 255) {
		if (opacity2 < 255) {
			opacity2 += 200 * dt;
		}
		if (opacity2 > 255) opacity2 = 255;
	}
	*/

	CP_Image_DrawAdvanced(playeridle, 130, 250, 130, 130, 255, 315); //(int)opacity2
	CP_Image_DrawAdvanced(enemyidle, 1300, 250, 130, 130, 255, 45); //fade player and enemies (int)opacity2
	CP_Image_Draw(gamelogo, -220, 80, 2000, 500, 255); //(int)opacity2
	

	/*if (opacity2 == 255) {
		if (opacity3 < 255) {
			opacity3 += 255 * dt;
		}
		if (opacity3 > 255) opacity3 = 255;
	}
	*/
	

	CP_Image_Draw(mainmenubutton, 120, 630, 350, 130, 255);//(int)opacity3

	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("PLAY", 295, 715);
	CP_Settings_NoFill();

	CP_Image_Draw(mainmenubutton, 1120, 630, 350, 130, 255);// (int)opacity3)

	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("EXIT", 1295, 715);
	CP_Settings_NoFill();

	CP_Image_Draw(mainmenubutton, 620, 630, 350, 130, 255); //fade buttons (int)opacity3

	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("CREDITS", 800, 715);
	CP_Settings_NoFill();

	//---------IMAGE OVERLAY----------//

	//if (opacity3 == 255) {

		if (IsAreaClicked(295, 665, 350, 130, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
			CP_Image_Draw(mainmenubutton2, 120, 630, 350, 130, 255);
			CP_Font_DrawText("PLAY", 295, 715);
		}

		if (IsAreaClicked(1315, 665, 350, 130, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
			CP_Image_Draw(mainmenubutton2, 1120, 630, 350, 130, 255);
			CP_Font_DrawText("EXIT", 1295, 715);
		}

		if (IsAreaClicked(815, 665, 350, 130, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
			CP_Image_Draw(mainmenubutton2, 620, 630, 350, 130, 255);
			CP_Font_DrawText("CREDITS", 800, 715);

		}

		//--------BUTTON PRESS----------//

		if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT)) { // when left click
			if (IsAreaClicked(295, 665, 350, 130, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
				CP_Engine_SetNextGameState(Level_master_Init, Level_master_Update, Level_master_Exit);
			} // go to level
		}

		if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT)) { // when left click
			if (IsAreaClicked(1315, 665, 350, 130, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
				CP_Engine_Terminate();//exits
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