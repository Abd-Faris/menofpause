#include "cprocessing.h"
#include "utils.h"
#include "Levels.h"

CP_Image levelwall, levelbg, endpoint, keypng, lock, unlocked, portalpng, portalpng2;

void drawmap(int map[], int *mapX, int *mapY, int *mapS) {
	int x, y, xo, yo;
	float szX, szY;
	
	levelwall = CP_Image_Load("Assets/graphics/wall.png");
	levelbg = CP_Image_Load("Assets/graphics/gamebackground.png");
	lock = CP_Image_Load("Assets/graphics/lock.png");
	keypng = CP_Image_Load("Assets/graphics/key.png");
	endpoint = CP_Image_Load("Assets/graphics/checkpoint.png");



	for (y = 0; y < *mapY; y++) {// check for row
		for (x = 0; x < *mapX; x++) {//check for collum

			CP_Settings_ImageMode(CP_POSITION_CENTER);
			CP_Settings_NoStroke();
			
			xo = (x * *mapS);
			yo = (y * *mapS);
			/*
			0 - playable area
			1 - wall
			2 - player
			3 - gate (stays open on death)
			4 - key (respawns on death)
			5 - end
			6 - noKey (triggers if player collides with key)
			7 - checkpoint
			*/
			//default background
			CP_Image_Draw(levelbg, xo + *mapS / 2, yo + *mapS / 2, *mapS, *mapS, 255);
			switch (map[y * *mapX + x]) {
			case 0: //playable area
			//case 6: //key collected
				break;
			case 1: //wall
				CP_Image_Draw(levelwall, xo + *mapS / 2, yo + *mapS / 2, *mapS, *mapS, 255);
				break;
			case 3: //lock over playable area
				szX = 100.0f * (*mapS / 100.0f), szY = 100.0f * (*mapS / 100.0f);
				CP_Image_Draw(lock, xo + *mapS / 2, yo + *mapS / 2, szX, szY, 255);
				break;
			case 4: //key
				szX = 100.0f * (*mapS / 100.0f), szY = 100.0f * (*mapS / 100.0f);
				CP_Image_Draw(keypng, xo + *mapS / 2, yo + *mapS / 2, szX, szY, 255);
				break;
			case 5: //endpoint
				szX = 100.0f * (*mapS / 100.0f), szY = 100.0f * (*mapS / 100.0f);
				CP_Image_Draw(endpoint, xo + *mapS / 2, yo + *mapS / 2, szX, szY, 255);
				break;
			case 6: //key collected
				break;
			default://defaults to playable area
				CP_Image_Draw(levelbg, xo + *mapS / 2, yo + *mapS / 2, *mapS, *mapS, 255);
				break;
			}
			
		}
		
	}

}

void drawkey(CP_Vector* key, int* mapS) {

	float szX = 75.0f * (*mapS / 100.0f), szY = 75.0f * (*mapS / 100.0f);
	keypng = CP_Image_Load("Assets/graphics/key.png");
	CP_Settings_ImageMode(CP_POSITION_CENTER);
	CP_Image_Draw(keypng, key->x, key->y, szX, szY, 255);
	//CP_Color yellow = CP_Color_Create(255, 255, 0, 255);
	//CP_Settings_Fill(yellow);
	//CP_Settings_RectMode(CP_POSITION_CENTER);
	//CP_Graphics_DrawRect(key->x, key->y, 50.0f, 50.0f);
}

void drawgate(CP_Vector* gate, int* mapS) {

	float szX = 100.0f * (*mapS / 100.0f), szY = 100.0f * (*mapS / 100.0f);
	lock = CP_Image_Load("Assets/graphics/lock.png");
	CP_Settings_ImageMode(CP_POSITION_CENTER);
	CP_Image_Draw(lock, gate->x, gate->y, szX, szY, 255);
	//CP_Color red = CP_Color_Create(255, 0, 0, 255);
	//CP_Settings_Fill(red);
	//CP_Settings_RectMode(CP_POSITION_CENTER);
	//CP_Graphics_DrawRect(gate->x, gate->y, 25.0f, 100.0f);
}

void drawgend(CP_Vector* end, int* mapS) {

	float szX = 100.0f * (*mapS / 100.0f), szY = 100.0f * (*mapS / 100.0f);
	endpoint = CP_Image_Load("Assets/graphics/checkpoint.png");
	CP_Settings_ImageMode(CP_POSITION_CENTER);
	CP_Image_Draw(endpoint, end->x, end->y, szX, szY, 255);
	//CP_Color green = CP_Color_Create(0, 255, 0, 255);
	//CP_Settings_Fill(green);
	//CP_Settings_RectMode(CP_POSITION_CENTER);
	//CP_Graphics_DrawRect(end->x, end->y, 100.0f, 100.0f);
}

void drawgportal (CP_Vector* portal, int* mapS) {


	float szX = 150.0f * (*mapS / 100.0f), szY = 150.0f * (*mapS / 100.0f);
	portalpng = CP_Image_Load("Assets/graphics/portal_1.png");
	portalpng2 = CP_Image_Load("Assets/graphics/portal_2.png");

	CP_Settings_ImageMode(CP_POSITION_CENTER);

	static float totalelapsed = 0.0f;
	float dt = CP_System_GetDt();
	totalelapsed += dt;

	switch ((int)totalelapsed % 4) {
		case 0: CP_Image_Draw(portalpng, portal->x, portal->y, szX, szY, 255); break;
		case 1: CP_Image_Draw(portalpng2, portal->x, portal->y, 140, 140, 255); break;
		case 2: CP_Image_Draw(portalpng, portal->x, portal->y, 130, 130, 255); break;
		case 3: CP_Image_Draw(portalpng2, portal->x, portal->y, 140, 140, 255); break;
	}
	
	//CP_Color turquoise = CP_Color_Create(48, 213, 200, 255);
	//CP_Settings_Fill(turquoise);
	//CP_Settings_RectMode(CP_POSITION_CENTER);
	//CP_Graphics_DrawRect(portal->x, portal->y, 100.0f, 100.0f);
}

void drawportalkey(CP_Vector* key, int* mapS) {
	float szX = 50.0f * (*mapS / 100.0f), szY = 50.0f * (*mapS / 100.0f);
	CP_Color turquoise = CP_Color_Create(48, 213, 200, 255);

	CP_Settings_Fill(turquoise);
	CP_Settings_RectMode(CP_POSITION_CENTER);
	CP_Graphics_DrawRect(key->x, key->y, szX, szY);
}
