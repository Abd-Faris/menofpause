#include "cprocessing.h"
#include "utils.h"
#include "Levels.h"

CP_Image levelwall, levelbg, checkpoint, key, lock, unlocked, portal;

void drawmap(int map[], int *mapX, int *mapY, int *mapS) {
	int x, y, xo, yo;
	
	levelwall = CP_Image_Load("Assets/graphics/wall.png");
	levelbg = CP_Image_Load("Assets/graphics/gamebackground.png");


	//CP_Color white = CP_Color_Create(255, 255, 255, 255);
	//CP_Color grey = CP_Color_Create(125, 125, 125, 255);

	for (y = 0; y < *mapY; y++) {// check for row
		for (x = 0; x < *mapX; x++) {//check for collum

			CP_Settings_ImageMode(CP_POSITION_CENTER);
			CP_Settings_NoStroke();

			xo = (x * *mapS);
			yo = (y * *mapS);

			switch (map[y * *mapX + x]) {
			case 0:
				CP_Image_Draw(levelbg, xo + *mapS / 2, yo + *mapS / 2, *mapS, *mapS, 255);
				//CP_Settings_Fill(grey);
				break;
			case 1:
				CP_Image_Draw(levelwall, xo + *mapS / 2, yo + *mapS / 2, *mapS, *mapS, 255);
				//CP_Settings_Fill(white);
				break;
			default:
				CP_Image_Draw(levelbg, xo + *mapS / 2, yo + *mapS / 2, *mapS, *mapS, 255);
				//CP_Settings_Fill(grey);
				break;
			}
			
			//CP_Settings_RectMode(CP_POSITION_CENTER)
			//CP_Settings_NoStroke();
			//CP_Graphics_DrawRect(xo+*mapS/2, yo+*mapS / 2, *mapS, *mapS);
			
		}
	}
}

void drawkey(CP_Vector* key) {

	//key = CP_Image_Load
	CP_Color yellow = CP_Color_Create(255, 255, 0, 255);

	CP_Settings_Fill(yellow);
	CP_Settings_RectMode(CP_POSITION_CENTER);
	CP_Graphics_DrawRect(key->x, key->y, 50.0f, 50.0f);
}

void drawgate(CP_Vector* gate) {
	CP_Color red = CP_Color_Create(255, 0, 0, 255);

	CP_Settings_Fill(red);
	CP_Settings_RectMode(CP_POSITION_CENTER);
	CP_Graphics_DrawRect(gate->x, gate->y, 25.0f, 100.0f);
}

void drawgend(CP_Vector* end) {
	CP_Color green = CP_Color_Create(0, 255, 0, 255);

	CP_Settings_Fill(green);
	CP_Settings_RectMode(CP_POSITION_CENTER);
	CP_Graphics_DrawRect(end->x, end->y, 100.0f, 100.0f);
}

void drawgportal (CP_Vector* portal) {
	CP_Color turquoise = CP_Color_Create(48, 213, 200, 255);

	CP_Settings_Fill(turquoise);
	CP_Settings_RectMode(CP_POSITION_CENTER);
	CP_Graphics_DrawRect(portal->x, portal->y, 100.0f, 100.0f);
}

void drawportalkey(CP_Vector* key) {
	CP_Color turquoise = CP_Color_Create(48, 213, 200, 255);

	CP_Settings_Fill(turquoise);
	CP_Settings_RectMode(CP_POSITION_CENTER);
	CP_Graphics_DrawRect(key->x, key->y, 50.0f, 50.0f);
}
