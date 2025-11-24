// ---------------------------- - Gloomy's Escape----------------------------- //
// File:	credits.c
// Authors:	[Men of Pause]
// Brief:	This file shows the credits.
// 
// ------------------------------------------------------------------------- //

// ------INCLUDE FILES------------------------------------------------------ //
#include "cprocessing.h"
#include "newmainmenu.h"

// Global Variables
CP_Font pixel;
CP_Image digipen, bg, mainbg;
CP_Vector digilogo; 
extern CP_Sound menu;
CP_Sound credits;
static float totalElapsedTime;
int opac;
enum { amountofcred = 17 };

// ~ Brief:	struct to contain x y coordinates of text
struct textpos {
	float x;
	float y;
};

// ~ Brief:	struct array to contain x y coordinates of all text
struct textpos text[amountofcred];


void credits_Init(void) {
	CP_Sound_Free(menu);

	struct textpos init[] = {
		{ 800, 400 }, // teamname
		{ 800, 1000 }, // lecturers start
		{ 800, 1100 },
		{ 800, 1200 },
		{ 800, 1300 },
		{ 800, 1800 }, // Our Names
		{ 800, 1900 },
		{ 800, 2000 },
		{ 800, 2100 },
		{ 800, 2200 },
		{ 800, 2300 },
		{ 800, 2800 }, // Assets
		{ 800, 3000 }, // art
		{ 800, 3100 },
		{ 800, 3200 },
		{ 800, 3400 }, // music
		{ 800, 3500 },
	};

	for (int i = 0; i < amountofcred; i++) {
		text[i] = init[i];
	}

	pixel = CP_Font_Load("Assets/BoldPixels.ttf");
	digipen = CP_Image_Load("Assets/DigiPen_Singapore_WEB_RED.png");
	credits = CP_Sound_LoadMusic("Assets/goofyahh.wav");
	bg = CP_Image_Load("Assets/graphics/losebg.png");
	mainbg = CP_Image_Load("Assets/graphics/mainmenubg.png");
	CP_Sound_Play(credits);

	digilogo = CP_Vector_Set(450, 50);
	totalElapsedTime = 0;
	opac = 255;
}

void credits_Update(void) {
	CP_Image_Draw(mainbg, 0, 0, 1600, 900, 255);
	CP_Image_Draw(bg, 0, 0, 1600, 900, opac);
	float currentElapsedTime = CP_System_GetDt();
	totalElapsedTime += currentElapsedTime;
	if ((totalElapsedTime) >= 2) {
		digilogo.y -= 225 * CP_System_GetDt();
		for (int i = 0; i < amountofcred; i++) {
			text[i].y -= 225 * currentElapsedTime;
		}
	}
	CP_Image_Draw(digipen, digilogo.x, digilogo.y, 700, 200, 255);
	CP_Font_Set(pixel);
	CP_Settings_Fill(CP_Color_Create(255, 255, 255, 255));
	CP_Settings_TextSize(130.0f);
	CP_Font_DrawText("Men of Pause Production", text[0].x, text[0].y); // write 
	CP_Font_DrawText("Lecturers", text[1].x, text[1].y);
	CP_Settings_TextSize(80.0f);
	CP_Font_DrawText("Gerald", text[2].x, text[2].y);
	CP_Font_DrawText("Tommy", text[3].x, text[3].y);
	CP_Font_DrawText("Dr. Soroor", text[4].x, text[4].y);

	CP_Settings_TextSize(130.0f);
	CP_Font_DrawText("Our Team", text[5].x, text[5].y);
	CP_Settings_TextSize(80.0f);
	CP_Font_DrawText("Faris", text[6].x, text[6].y);
	CP_Font_DrawText("Ivan", text[7].x, text[7].y);
	CP_Font_DrawText("Izzat the goat", text[8].x, text[8].y);
	CP_Font_DrawText("Shao Wei", text[9].x, text[9].y);
	CP_Font_DrawText("Zi Hao", text[10].x, text[10].y);

	CP_Settings_TextSize(130.0f);
	CP_Font_DrawText("Assets", text[11].x, text[11].y);

	CP_Settings_TextSize(100.0f);
	CP_Font_DrawText("Art", text[12].x, text[12].y);
	CP_Font_DrawText("Music", text[15].x, text[15].y);

	CP_Settings_TextSize(80.0f);
	CP_Font_DrawText("piskel", text[13].x, text[13].y);
	CP_Font_DrawText("gimp", text[14].x, text[14].y);
	CP_Font_DrawText(" Bosca Ceoil The Blue Album", text[16].x, text[16].y);



	CP_Settings_NoFill();

	if (text[amountofcred - 1].y <= -100) {
		opac -= (int)(CP_System_GetDt() * 300);
		if (opac <= 0) {
		CP_Engine_SetNextGameState(New_Main_Menu_Init, New_Main_Menu_Update, New_Main_Menu_Exit);
		}
	}
	if (CP_Input_KeyTriggered(KEY_ESCAPE) || CP_Input_KeyTriggered(KEY_Q)) {
		CP_Engine_SetNextGameState(New_Main_Menu_Init, New_Main_Menu_Update, New_Main_Menu_Exit);
	}
}
void credits_Exit(void) {
	CP_Sound_Free(credits);
	
}