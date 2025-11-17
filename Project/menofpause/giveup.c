#include "cprocessing.h"
//#include "Levels.h"
#include <stdio.h>
#include "levels.h"
#include "newmainmenu.h"
#include "control.h"
#include "Levels_Var.h"

extern int die, inttime, min;
CP_Vector text;
CP_Font myFont;
float fades;
CP_Sound loserSFX = NULL;
extern CP_Sound bgmusic;

void giveup_Init(void) {
    // cuts bg music
    CP_Sound_Free(bgmusic);

    myFont = CP_Font_Load("Assets/Exo2-Regular.ttf");
    CP_Graphics_ClearBackground(CP_Color_Create(20, 20, 20, 255));
    fades = 255.0f;

    //music assets
    loserSFX = CP_Sound_Load("Assets/music/lose.wav");
    CP_Sound_Play(loserSFX);
}

void giveup_Update(void) {
    CP_Graphics_ClearBackground(CP_Color_Create(20, 20, 20, 255));
    CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER, CP_TEXT_ALIGN_V_BASELINE);
    text = CP_Vector_Set(CP_System_GetWindowWidth() / 2.0f, CP_System_GetWindowHeight() / 2.0f);

    CP_Settings_TextSize(CP_System_GetWindowWidth() / 20.0f);

    CP_Settings_Fill(CP_Color_Create(255, 0, 0, 255));

    char lose[100] = { 0 };
    sprintf_s(lose, 100, "You Give Up L :( Death: %d Time: %02d:%02d", die, min, inttime);
    CP_Font_DrawText(lose, text.x, text.y);
    fades -= 2.0f;
    if (fades <= 0.0f) {
        fades = 0.0f;
    }
    if (fades > 0.0f) {
        CP_Settings_RectMode(CP_POSITION_CORNER);
        CP_Settings_Fill(CP_Color_Create(255, 50, 50, ((int)fades)));
        CP_Graphics_DrawRect(0.0f, 0.0f, CP_System_GetWindowWidth(), CP_System_GetWindowHeight());

    }
    CP_Color red = CP_Color_Create(255, 0, 0, 255);
    CP_Settings_RectMode(CP_POSITION_CENTER);
   // CP_Graphics_DrawRect(800, 600, 300, 200);
    //CP_Color black = CP_Color_Create(0, 0, 0, 255);
   // CP_Settings_Fill(black);
    CP_Settings_TextSize(65.0f);
    CP_Font_DrawText("click anywhere to go back to main menu", 800, 600);
    //if (IsAreaClicked(800, 600, 300, 200, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
        if (CP_Input_MouseClicked() == 1) {
            CP_Engine_SetNextGameState(New_Main_Menu_Init, New_Main_Menu_Update, New_Main_Menu_Exit);
       // }


    }
}

void giveup_Exit(void) {
    die = 0;
    inttime = 0;
    CP_Sound_StopAll();
    reset_game();

}