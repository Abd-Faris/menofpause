#include "cprocessing.h"
#include "mainmenu.h"
#include "utils.h"
#include "keylock.h"



float keyX = 750.0f;
float keyY = 350.0f;

void Key_Init(void) {
    keyX = 750;
    keyY = 350;
}

void Key_Update(void) {
    CP_Graphics_ClearBackground(CP_Color_Create(150, 150, 150, 255));

    // Draw key
    CP_Settings_Fill(CP_Color_Create(255, 255, 0, 255));
    CP_Settings_RectMode(CP_POSITION_CENTER);
    CP_Graphics_DrawRect(keyX, keyY, 50.0f, 50.0f);
}

void Key_Exit(void) {}