#include "cprocessing.h"

CP_Font pixel;
CP_Image digipen;
CP_Vector digilogo, text1;

static float totalElapsedTime;
#define amountofcred 2

void credits_Init(void) {
	pixel = CP_Font_Load("Assets/BoldPixels.ttf");
	digipen = CP_Image_Load("Assets/DigiPen_Singapore_WEB_RED.png");
	digilogo = CP_Vector_Set(450, 100);
	text1 = CP_Vector_Set(800, 500);
	
	static float totalElapsedTime = 0;
	
}

void credits_Update(void) {
	CP_Graphics_ClearBackground(CP_Color_Create(150, 150, 150, 255));
	float currentElapsedTime = CP_System_GetDt();
	totalElapsedTime += currentElapsedTime;
	if ((totalElapsedTime) >= 3) {
		digilogo.y -= 200 * CP_System_GetDt();
		text1.y -= 200 * CP_System_GetDt();
	}
	CP_Image_Draw(digipen, digilogo.x, digilogo.y, 700, 200, 255);
	CP_Font_Set(pixel);
	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("Men of Pause Productions", text1.x, text1.y); // write 
	CP_Settings_NoFill();
}
void credits_Exit(void) {

}