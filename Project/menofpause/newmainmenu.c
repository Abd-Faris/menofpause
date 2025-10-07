#include "cprocessing.h"
#include "utils.h"
#include "game.h"

CP_Image digipen;

void New_Main_Menu_Init(void){
	digipen = CP_Image_Load("Assets/DigiPen_Singapore_WEB_RED.png");
	CP_Settings_ImageMode(CP_POSITION_CORNER);
	CP_Settings_ImageWrapMode(CP_IMAGE_WRAP_CLAMP);
}

void New_Main_Menu_Update(void){
	CP_Graphics_ClearBackground(CP_Color_Create(150, 150, 150, 255));
	CP_Image_Draw(digipen, 0, 0, CP_Image_GetWidth(digipen), CP_Image_GetHeight(digipen), 255);
}

void New_Main_Menu_Exit(void){
	CP_Image_Free(digipen);
}