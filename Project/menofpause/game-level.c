#include "cprocessing.h"
#include "utils.h"
#include "Levels.h"
#include "Levels_Var.h"
#include <stdio.h>

CP_Image levelwall, levelbg, endpoint, keypng, lock, unlocked, portalpng, portalpng2;

int collide(float ax, float ay, float asizex, float asizey, float bx, float by, float bsizex, float bsizey);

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
			CP_Font_Set(CP_Font_Load("Assets/BoldPixels.ttf"));
			CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
			CP_Settings_TextSize(30.f);
			CP_Settings_NoStroke();
			
			xo = (x * *mapS);
			yo = (y * *mapS);
			/*
			0 - playable area
			1 - wall
			2 - player
			3 - lock (stays open on death)
			5 - end
			7 - checkpoint
			*/
			//default background
			CP_Image_Draw(levelbg, xo + *mapS / 2, yo + *mapS / 2, *mapS, *mapS, 255);
			switch (map[y * *mapX + x]) {
			case 0: //playable area
				break;
			case 1: //wall
				CP_Image_Draw(levelwall, xo + *mapS / 2, yo + *mapS / 2, *mapS, *mapS, 255);
				break;
			
			case 3: //lock over playable area
				szX = 100.0f * (*mapS / 100.0f), szY = 100.0f * (*mapS / 100.0f);
				CP_Image_Draw(lock, xo + *mapS / 2, yo + *mapS / 2, szX, szY, 255);
				break;
			case 5: //endpoint
				szX = 100.0f * (*mapS / 100.0f), szY = 100.0f * (*mapS / 100.0f);
				CP_Image_Draw(endpoint, xo + *mapS / 2, yo + *mapS / 2, szX, szY, 255);
				CP_Font_DrawText("END", (xo + *mapS / 2), (yo + *mapS / 2));
				break;
			case 7: //checkpoint
				szX = 100.0f * (*mapS / 100.0f), szY = 100.0f * (*mapS / 100.0f);
				CP_Image_Draw(endpoint, xo + *mapS / 2, yo + *mapS / 2, szX, szY, 255);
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
}

void drawkeyabove(CP_Vector* key, int* mapS) {

	float szX = 75.0f * (*mapS / 100.0f), szY = 75.0f * (*mapS / 100.0f);
	float posK = 80.0f * (*mapS / 100.0f);
	keypng = CP_Image_Load("Assets/graphics/key.png");
	CP_Settings_ImageMode(CP_POSITION_CENTER);
	CP_Image_Draw(keypng, key->x, (key->y) - posK, szX, szY, 255);
}

void drawkeygame(CP_Vector* player, struct Position* key, int* mapS, int *playerKeys) {

	//if boolean false, do not print
	if (!(key->print)) return;

	float szX = 75.0f * (*mapS / 100.0f), szY = 75.0f * (*mapS / 100.0f);
	float tileS = *mapS;
	float playerS = 70.0f * (tileS / 100.0f);
	//check if player intersect key
	if (collide(player->x, player->y, playerS, playerS, key->x, key->y, szX, szY)) {
		key->print = 0;
		(*playerKeys)++;
	}

	

	keypng = CP_Image_Load("Assets/graphics/key.png");
	CP_Settings_ImageMode(CP_POSITION_CENTER);
	CP_Image_Draw(keypng, key->x, key->y, szX, szY, 255);
}

void drawgate(CP_Vector* gate, int* mapS) {

	float szX = 100.0f * (*mapS / 100.0f), szY = 100.0f * (*mapS / 100.0f);
	lock = CP_Image_Load("Assets/graphics/lock.png");
	CP_Settings_ImageMode(CP_POSITION_CENTER);
	CP_Image_Draw(lock, gate->x, gate->y, szX, szY, 255);
}

void drawgend(CP_Vector* end, int* mapS) {

	float szX = 100.0f * (*mapS / 100.0f), szY = 100.0f * (*mapS / 100.0f);
	endpoint = CP_Image_Load("Assets/graphics/checkpoint.png");
	CP_Settings_ImageMode(CP_POSITION_CENTER);
	CP_Image_Draw(endpoint, end->x, end->y, szX, szY, 255);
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
}

void drawportalkey(CP_Vector* key, int* mapS) {
	float szX = 50.0f * (*mapS / 100.0f), szY = 50.0f * (*mapS / 100.0f);
	CP_Color turquoise = CP_Color_Create(48, 213, 200, 255);

	CP_Settings_Fill(turquoise);
	CP_Settings_RectMode(CP_POSITION_CENTER);
	CP_Graphics_DrawRect(key->x, key->y, szX, szY);
}

int collide(float ax, float ay, float asizex, float asizey, float bx, float by, float bsizex, float bsizey) {
	//determine left right up down limit for A
	int aleft, aright, aup, adown;
	aleft  = ax - (asizex / 2.0f);
	aright = ax + (asizex / 2.0f);
	aup    = ay - (asizex / 2.0f);
	adown  = ay + (asizex / 2.0f);
	//determine left right up down limit for B
	int bleft, bright, bup, bdown;
	bleft  = bx - (bsizex / 2.0f);
	bright = bx + (bsizex / 2.0f);
	bup    = by - (bsizex / 2.0f);
	bdown  = by + (bsizex / 2.0f);

	//booleans to check for intersection in separate coords
	int intersectx, intersecty;
	intersectx = (bleft < aleft && aleft < bright) || (bleft < aright && aright < bright);
	intersecty = (bup < aup && aup < bdown) || (bup < adown && adown < bdown);

	if (intersectx && intersecty) return 1;
	return 0;
}

