#include "cprocessing.h"
#include "utils.h"
#include "Levels.h"

CP_Image levelwall, levelbg, endpoint, keypng, lock, unlocked, portalpng;

void drawmap(int map[], int *mapX, int *mapY, int *mapS) {
	int x, y, xo, yo;
	
	levelwall = CP_Image_Load("Assets/graphics/wall.png");
	levelbg = CP_Image_Load("Assets/graphics/gamebackground.png");
	

	for (y = 0; y < *mapY; y++) {// check for row
		for (x = 0; x < *mapX; x++) {//check for collum

			CP_Settings_ImageMode(CP_POSITION_CENTER);
			
			xo = (x * *mapS);
			yo = (y * *mapS);

			switch (map[y * *mapX + x]) {
			case 0:
				CP_Image_Draw(levelbg, xo + *mapS / 2, yo + *mapS / 2, *mapS, *mapS, 255);
				break;
			case 1:
				CP_Image_Draw(levelwall, xo + *mapS / 2, yo + *mapS / 2, *mapS, *mapS, 255);
				break;
			default:
				CP_Image_Draw(levelbg, xo + *mapS / 2, yo + *mapS / 2, *mapS, *mapS, 255);
				break;

				CP_Settings_NoStroke();
			}
			
		}
		
	}

}

void drawkey(CP_Vector* key) {

	keypng = CP_Image_Load("Assets/graphics/key.png");
	CP_Settings_ImageMode(CP_POSITION_CENTER);
	CP_Image_Draw(keypng, key->x, key->y, 75.0f, 75.0f, 255);
	//CP_Color yellow = CP_Color_Create(255, 255, 0, 255);
	//CP_Settings_Fill(yellow);
	//CP_Settings_RectMode(CP_POSITION_CENTER);
	//CP_Graphics_DrawRect(key->x, key->y, 50.0f, 50.0f);
}

void drawgate(CP_Vector* gate) {

	lock = CP_Image_Load("Assets/graphics/lock.png");
	CP_Settings_ImageMode(CP_POSITION_CENTER);
	CP_Image_Draw(lock, gate->x, gate->y, 140.0f, 130.0f, 255);
	//CP_Color red = CP_Color_Create(255, 0, 0, 255);
	//CP_Settings_Fill(red);
	//CP_Settings_RectMode(CP_POSITION_CENTER);
	//CP_Graphics_DrawRect(gate->x, gate->y, 25.0f, 100.0f);
}

void drawgend(CP_Vector* end) {

	endpoint = CP_Image_Load("Assets/graphics/checkpoint.png");
	CP_Settings_ImageMode(CP_POSITION_CENTER);
	CP_Image_Draw(endpoint, end->x, end->y, 100.0f, 100.0f, 255);
	//CP_Color green = CP_Color_Create(0, 255, 0, 255);
	//CP_Settings_Fill(green);
	//CP_Settings_RectMode(CP_POSITION_CENTER);
	//CP_Graphics_DrawRect(end->x, end->y, 100.0f, 100.0f);
}

void drawgportal (CP_Vector* portal) {

	portalpng = CP_Image_Load("Assets/graphics/portal_1.png");
	CP_Settings_ImageMode(CP_POSITION_CENTER);
	CP_Image_Draw(portalpng, portal->x, portal->y, 150.0f, 150.0f, 255);
	//CP_Color turquoise = CP_Color_Create(48, 213, 200, 255);
	//CP_Settings_Fill(turquoise);
	//CP_Settings_RectMode(CP_POSITION_CENTER);
	//CP_Graphics_DrawRect(portal->x, portal->y, 100.0f, 100.0f);
}

void drawportalkey(CP_Vector* key) {
	CP_Color turquoise = CP_Color_Create(48, 213, 200, 255);

	CP_Settings_Fill(turquoise);
	CP_Settings_RectMode(CP_POSITION_CENTER);
	CP_Graphics_DrawRect(key->x, key->y, 50.0f, 50.0f);
}
