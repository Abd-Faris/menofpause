#include "cprocessing.h"
//#include "Levels.h"
#include <stdio.h>

extern int die;
CP_Vector text;
CP_Font myFont;

void lose_Init(void) {
    myFont = CP_Font_Load("Assets/Exo2-Regular.ttf");
    CP_Graphics_ClearBackground(CP_Color_Create(20, 20, 20, 255));
}

void lose_Update(void) {
    CP_Graphics_ClearBackground(CP_Color_Create(20, 20, 20, 255));
    CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER, CP_TEXT_ALIGN_V_BASELINE);
    text = CP_Vector_Set(CP_System_GetWindowWidth() / 2.0f, CP_System_GetWindowHeight() / 2.0f);

    CP_Settings_TextSize(CP_System_GetWindowWidth() / 20.0f);
    CP_Settings_Fill(CP_Color_Create(255, 0, 0, 255));

    char lose[100] = { 0 };
    sprintf_s(lose, 100, "You died %d times", die);
    CP_Font_DrawText(lose, text.x, text.y);
}

void lose_Exit(void) {

}