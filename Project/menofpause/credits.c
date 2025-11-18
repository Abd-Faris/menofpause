#include "cprocessing.h"
#include "newmainmenu.h"

CP_Font pixel;
CP_Image digipen, bg;
CP_Vector digilogo; 
extern CP_Sound menu;
CP_Sound credits;
static float totalElapsedTime;
#define amountofcred 6

struct textpos {
	float x;
	float y;
};

struct textpos text[amountofcred];


void credits_Init(void) {
	CP_Sound_Free(menu);

	struct textpos init[] = {
		{ 800, 300 },
		{ 800, 400 },
		{ 800, 500 },
		{ 800, 600 },
		{ 800, 700 },
		{ 800, 800 }
	};

	for (int i = 0; i < amountofcred; i++) {
		text[i] = init[i];
	}

	pixel = CP_Font_Load("Assets/BoldPixels.ttf");
	digipen = CP_Image_Load("Assets/DigiPen_Singapore_WEB_RED.png");
	credits = CP_Sound_LoadMusic("Assets/goofyahh.wav");
	bg = CP_Image_Load("Assets/graphics/losebg.png");
	CP_Sound_PlayMusic(credits);
	digilogo = CP_Vector_Set(450, 50);
	totalElapsedTime = 0;
}

void credits_Update(void) {
	CP_Image_Draw(bg, 0, 0, 1600, 900, 255);
	float currentElapsedTime = CP_System_GetDt();
	totalElapsedTime += currentElapsedTime;
	if ((totalElapsedTime) >= 3) {
		digilogo.y -= 200 * CP_System_GetDt();
		for (int i = 0; i < amountofcred; i++) {
			text[i].y -= 200 * currentElapsedTime;
		}
	}
	CP_Image_Draw(digipen, digilogo.x, digilogo.y, 700, 200, 255);
	CP_Font_Set(pixel);
	CP_Settings_Fill(CP_Color_Create(255, 255, 255, 255));
	CP_Font_DrawText("Men of Pause Production", text[0].x, text[0].y); // write 
	CP_Font_DrawText("Gerald", text[1].x, text[1].y);
	CP_Font_DrawText("Tommy", text[2].x, text[2].y);
	CP_Font_DrawText("Soroor", text[3].x, text[3].y);
	CP_Font_DrawText("Vadim", text[4].x, text[4].y);
	CP_Font_DrawText("My GOAT Prasanna", text[5].x, text[5].y);
	CP_Settings_NoFill();

	if (text[5].y <= -100) {
		CP_Engine_SetNextGameState(New_Main_Menu_Init, New_Main_Menu_Update, New_Main_Menu_Exit);
	}
	if (CP_Input_KeyTriggered(KEY_ESCAPE) || CP_Input_KeyTriggered(KEY_Q)) {
		CP_Engine_SetNextGameState(New_Main_Menu_Init, New_Main_Menu_Update, New_Main_Menu_Exit);
	}
}
void credits_Exit(void) {
	CP_Sound_Free(credits);
	
}