#include "cprocessing.h"
//#include "Levels.h"
#include <stdio.h>
#include "levels.h"

extern int die, inttime, min;
CP_Vector text;
CP_Font myFont;
float fades;


void giveup_Init(void) {
    myFont = CP_Font_Load("Assets/Exo2-Regular.ttf");
    CP_Graphics_ClearBackground(CP_Color_Create(20, 20, 20, 255));
    fades = 255.0f;
}

void giveup_Update(void) {
    CP_Graphics_ClearBackground(CP_Color_Create(20, 20, 20, 255));
    CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER, CP_TEXT_ALIGN_V_BASELINE);
    text = CP_Vector_Set(CP_System_GetWindowWidth() / 2.0f, CP_System_GetWindowHeight() / 2.0f);

    CP_Settings_TextSize(CP_System_GetWindowWidth() / 20.0f);

    CP_Settings_Fill(CP_Color_Create(255, 0, 0, 255));

    char lose[100] = { 0 };
    sprintf_s(lose, 100, "You Give Up L :( \n Death: %d\n Time: %02d:%02d", die, min, inttime);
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
    if (CP_Input_KeyTriggered(KEY_Q))
    {
        CP_Engine_SetNextGameState(Level_Menu_Init, Level_Menu_Update, Level_Menu_Exit);
    }


}

void giveup_Exit(void) {
    die = 0;
    inttime = 0;
}