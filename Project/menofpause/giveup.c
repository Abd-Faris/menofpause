// -----------------------------Gloomy's Escape----------------------------- //
// File:	giveup.c
// Authors:	[Men of Pause]
// Brief:	Lose gamestate for when the player gives up
// 
// ------------------------------------------------------------------------- //

// ------INCLUDE FILES------------------------------------------------------ //

#include "cprocessing.h"
#include <stdio.h>
#include "levels.h"
#include "newmainmenu.h"
#include "control.h"
#include "Levels_Var.h"
// Global Variables
extern int die, inttime, min;
CP_Vector text;
CP_Font myFont;
float fades;
CP_Sound loserSFX = NULL;
extern CP_Sound bgmusic;
CP_Image losebg, losebut;

void giveup_Init(void) {
    //load assets
    losebg = CP_Image_Load("Assets/graphics/losebg.png");
    losebut = CP_Image_Load("Assets/graphics/losehud.png");
    // cuts bg music
    CP_Sound_Free(bgmusic);
    //loads font
    myFont = CP_Font_Load("Assets/Exo2-Regular.ttf");
    CP_Graphics_ClearBackground(CP_Color_Create(20, 20, 20, 255));
    //inits fade value
    fades = 255.0f;
    //music assets
    loserSFX = CP_Sound_Load("Assets/music/lose.wav");
    CP_Sound_Play(loserSFX);
}

void giveup_Update(void) {
    //CP Settings
    CP_Settings_ImageMode(CP_POSITION_CORNER);
    CP_Image_Draw(losebg, 0.f, 0.f, (float)CP_Image_GetWidth(losebg), (float)CP_Image_GetHeight(losebg), 255);
    CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER, CP_TEXT_ALIGN_V_BASELINE);
    text = CP_Vector_Set(CP_System_GetWindowWidth() / 2.0f, CP_System_GetWindowHeight() / 2.0f);
    CP_Settings_TextSize(CP_System_GetWindowWidth() / 20.0f);
    CP_Settings_Fill(CP_Color_Create(255, 0, 0, 255));
    
    //draw asset
    CP_Image_Draw(losebut, -100, 300, 2000, 400, 255);

    //display statistics
    char lose[100] = { 0 };
    sprintf_s(lose, 100, "You Gave Up! Time Taken: %02d:%02d",min, inttime);
    CP_Font_DrawText(lose, text.x, text.y);
    //fade in effect
    fades -= 2.0f;
    if (fades <= 0.0f) {
        fades = 0.0f;
    }

    //bottom text
    CP_Settings_TextSize(65.0f);
    CP_Font_DrawText("click anywhere to go back to level menu", 800, 600);
    //if left click, go to main menu
    if (CP_Input_MouseClicked() == 1) {
        CP_Engine_SetNextGameState(Level_Menu_Init, Level_Menu_Update, Level_Menu_Exit);
    }

    //fade in effect
    if (fades > 0.0f) {
        CP_Settings_RectMode(CP_POSITION_CORNER);
        CP_Settings_Fill(CP_Color_Create(255, 50, 50, ((int)fades)));
        CP_Graphics_DrawRect(0.0f, 0.0f, (float)CP_System_GetWindowWidth(), (float)CP_System_GetWindowHeight());

    }
}

void giveup_Exit(void) {
    //resets death count and timer
    die = 0;
    inttime = 0;
    CP_Sound_StopAll();
    reset_game();

}