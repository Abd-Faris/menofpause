#pragma once
// ---------------------------- - Gloomy's Escape----------------------------- //
// File:	credits.c
// Authors:	[Men of Pause]
// Brief:	This file contains and displays the credits
// 
// ------------------------------------------------------------------------- //


// ------INCLUDE FILES------------------------------------------------------ //

#include "cprocessing.h"
#include "newmainmenu.h"

// Global Variables
CP_Font pixel;
CP_Image digipen, bg, mainbg, moplogo;
CP_Vector digilogo, mopxy; 
extern CP_Sound menu;
CP_Sound credits;
static float totalElapsedTime;
int opac;
enum { amountofcred = 20 };

// ~ Brief:	struct to contain x y coordinates of text
struct textpos {
	float x;
	float y;
};

// ~ Brief:	struct array to contain x y coordinates of all text
struct textpos text[amountofcred];

// ~ Brief:	Initialise positions of text in the credits
void credits_Init(void) {
	CP_Sound_Free(menu);

	//init text position
	struct textpos init[] = {
		{ 800, 400 },  // Men of Pause
		{ 800, 1000 }, // Executives
		{ 800, 1100 },
		{ 800, 1200 },
		{ 800, 1500 }, // Instructors
		{ 800, 1600 },
		{ 800, 1700 },
		{ 800, 1800 },
		{ 800, 2100 }, // Team Members
		{ 800, 2200 },
		{ 800, 2300 },
		{ 800, 2400 },
		{ 800, 2500 },
		{ 800, 2600 },
		{ 800, 2900 }, // Assets Title
		{ 800, 3000 }, // Art
		{ 800, 3100 },
		{ 800, 3200 },
		{ 800, 3400 }, // Music
		{ 800, 3500 },
	};
	for (int i = 0; i < amountofcred; i++) {
		text[i] = init[i];
	}

	// ------LOADING AND DISPLAYING ASSETS------------------------------------- //

	moplogo = CP_Image_Load("Assets/graphics/MOP logo.png");
	pixel = CP_Font_Load("Assets/BoldPixels.ttf");
	digipen = CP_Image_Load("Assets/DigiPen_Singapore_WEB_RED.png");
	credits = CP_Sound_LoadMusic("Assets/goofyahh.wav");
	bg = CP_Image_Load("Assets/graphics/losebg.png");
	mainbg = CP_Image_Load("Assets/graphics/mainmenubg.png");
	
	//Plays Music
	CP_Sound_Play(credits);
	//Prints Logos
	digilogo = CP_Vector_Set(450, 50);
	mopxy = CP_Vector_Set(600, 450);
	totalElapsedTime = 0;
	opac = 255;
}

void credits_Update(void) {
	
	//Prints BG
	CP_Image_Draw(mainbg, 0, 0, 1600, 900, 255);

	//Fade in/out Effect
	CP_Image_Draw(bg, 0, 0, 1600, 900, opac);
	float currentElapsedTime = CP_System_GetDt();
	totalElapsedTime += currentElapsedTime;
	if ((totalElapsedTime) >= 2) {
		digilogo.y -= 225 * CP_System_GetDt();
		mopxy.y -= 225 * CP_System_GetDt();
		for (int i = 0; i < amountofcred; i++) {
			text[i].y -= 225 * currentElapsedTime;
		}
	}

	// ------LOADING AND DISPLAYING ASSETS------------------------------------- //
	CP_Image_Draw(digipen, digilogo.x, digilogo.y, 700, 200, 255);
	CP_Image_Draw(moplogo, mopxy.x, mopxy.y, 391, 357, 255);
	CP_Font_Set(pixel);
	CP_Settings_Fill(CP_Color_Create(255, 255, 255, 255));
	CP_Settings_TextSize(130.0f);
	CP_Font_DrawText("Men of Pause Production", text[0].x, text[0].y); // write 
	CP_Font_DrawText("Digipen Executives", text[1].x, text[1].y);
	CP_Settings_TextSize(80.0f);
	CP_Font_DrawText("President Claude Comair", text[2].x, text[2].y);
	CP_Font_DrawText("Prasanna Ghali", text[3].x, text[3].y);

	CP_Settings_TextSize(130.0f);
	CP_Font_DrawText("Instructors", text[4].x, text[4].y);

	CP_Settings_TextSize(80.0f);
	CP_Font_DrawText("Gerald", text[5].x, text[5].y);
	CP_Font_DrawText("Tommy", text[6].x, text[6].y);
	CP_Font_DrawText("Dr. Sooroor", text[7].x, text[7].y);

	CP_Settings_TextSize(130.0f);
	CP_Font_DrawText("Our Team", text[8].x, text[8].y);
	CP_Settings_TextSize(80.0f);
	CP_Font_DrawText("Faris", text[9].x, text[9].y);
	CP_Font_DrawText("Ivan", text[10].x, text[10].y);
	CP_Font_DrawText("Izzat the goat", text[11].x, text[11].y);
	CP_Font_DrawText("Shao Wei", text[12].x, text[12].y);
	CP_Font_DrawText("Zi Hao", text[13].x, text[13].y);

	CP_Settings_TextSize(130.0f);
	CP_Font_DrawText("Assets", text[14].x, text[14].y);

	CP_Settings_TextSize(100.0f);
	CP_Font_DrawText("Art", text[15].x, text[15].y);
	CP_Font_DrawText("Music", text[18].x, text[18].y);

	CP_Settings_TextSize(80.0f);
	CP_Font_DrawText("piskel", text[16].x, text[16].y);
	CP_Font_DrawText("gimp", text[17].x, text[17].y);
	CP_Font_DrawText(" Bosca Ceoil The Blue Album", text[19].x, text[19].y);



	CP_Settings_NoFill();


	//Fade in/out Effect
	if (text[amountofcred - 1].y <= -100) {
		opac -= (int)(CP_System_GetDt() * 300);
		if (opac <= 0) {
		CP_Engine_SetNextGameState(New_Main_Menu_Init, New_Main_Menu_Update, New_Main_Menu_Exit);
		}
	}

	//Quit when keybind pressed
	if (CP_Input_KeyTriggered(KEY_ESCAPE) || CP_Input_KeyTriggered(KEY_Q)) {
		CP_Engine_SetNextGameState(New_Main_Menu_Init, New_Main_Menu_Update, New_Main_Menu_Exit);
	}
}
void credits_Exit(void) {
	//free music
	CP_Sound_Free(credits);
	
}