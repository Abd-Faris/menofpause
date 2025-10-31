#include "cprocessing.h"

CP_Font pixel;
CP_Image digipen;

void credits_Init(void) {
	pixel = CP_Font_Load("Assets/BoldPixels.ttf");
	digipen = CP_Image_Load("Assets/DigiPen_Singapore_WEB_RED.png");
}
	
void credits_Update(void) {
	CP_Image_Draw(digipen, 300, 0, 840, 100, 255);
	CP_Font_Set(pixel);
	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
	CP_Font_DrawText("Men of Pause Productions", 600, 200); // write 
	CP_Settings_NoFill();
}
void credits_Exit(void) {

}