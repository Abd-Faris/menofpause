#include "cprocessing.h"
#include "newmainmenu.h"

CP_Image digipen;
int opacity;

void logo_init(void) {
	digipen = CP_Image_Load("Assets/DigiPen_Singapore_WEB_RED.png");
	CP_Settings_ImageMode(CP_POSITION_CORNER);
	CP_Settings_ImageWrapMode(CP_IMAGE_WRAP_CLAMP);
	opacity = 255;
}
void logo_update(void) {
	float dt = CP_System_GetDt();
	CP_Graphics_ClearBackground(CP_Color_Create(150, 150, 150, 255));

	static float totalElapsedTime = 0;
	totalElapsedTime += dt;
	float totalSeconds = CP_System_GetSeconds();

	CP_Image_Draw(digipen, CP_System_GetWindowWidth() / 40.0f, CP_System_GetWindowHeight() / 4.5f, CP_Image_GetWidth(digipen), CP_Image_GetHeight(digipen), opacity);

	if (totalSeconds >= 5) {
		if (opacity > 0) {
			opacity -= 600 * dt;
		}
		if (opacity <= 0) {
			CP_Engine_SetNextGameState(New_Main_Menu_Init, New_Main_Menu_Update, New_Main_Menu_Exit);
		}

	}
}
void logo_exit(void) {
	CP_Image_Free(digipen);
}