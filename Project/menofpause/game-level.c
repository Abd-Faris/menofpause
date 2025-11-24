#pragma once
// -----------------------------Gloomy's Escape----------------------------- //
// File:	game-level.c
// Authors:	[Men of Pause]
// Brief:	This file contains the function definitions of all functions
//			responsible for drawing assets onto the screen. This includes the
//			map, locks, keys, portals, checkpoints, ect.
// 
// ------------------------------------------------------------------------- //

#include "cprocessing.h"
#include "Levels.h"
#include "Levels_Var.h"
#include <stdio.h>
#include "control.h"

CP_Image levelwall, levelbg, endpoint, checkpoint1, checkpoint2, keypng, lock, unlocked, portalpng, portalpng2, checkpointtile, pausebg;
CP_Color blur, grey, red, green;
CP_Image playeridle, button, buttonhover, pausebutton1, pausebutton2;
CP_Font myfont;

//function for general collision (in this file)
int collide(float ax, float ay, float asizex, float asizey, float bx, float by, float bsizex, float bsizey);

// ------------------------------------ MAP -------------------------------- //
void drawmap_Wall_floor(int map[], int* mapX, int* mapY, int* mapS) {
	int x, y, xo, yo;

	levelwall = CP_Image_Load("Assets/graphics/wall_2.png");
	levelbg = CP_Image_Load("Assets/graphics/gamebackground.png");
	lock = CP_Image_Load("Assets/graphics/lock.png");
	keypng = CP_Image_Load("Assets/graphics/key.png");
	endpoint = CP_Image_Load("Assets/graphics/endpoint.png");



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
			CP_Image_Draw(levelbg, (float)xo + *mapS / 2, (float)yo + *mapS / 2, (float)*mapS, (float)*mapS, 255);
			switch (map[(y * *mapX + x)]) {
			case 0: //playable area
				break;
			case 1: //wall
				CP_Image_Draw(levelwall, (float)xo + *mapS / 2, (float)yo + *mapS / 2, (float)*mapS, (float)*mapS, 255);
				break;

			default://defaults to playable area
				CP_Image_Draw(levelbg, (float)xo + *mapS / 2, (float)yo + *mapS / 2, (float)*mapS, (float)*mapS, 255);
				break;
			}

		}

	}

}

//TO BE DELETED AFTER LEVEL EDITOR INTEGRATION
void drawmap(int map[], int *mapX, int *mapY, int *mapS) {
	int x, y, xo, yo;
	float szX, szY;
	
	levelwall = CP_Image_Load("Assets/graphics/wall_2.png");
	levelbg = CP_Image_Load("Assets/graphics/gamebackground.png");
	lock = CP_Image_Load("Assets/graphics/lock.png");
	keypng = CP_Image_Load("Assets/graphics/key.png");
	endpoint = CP_Image_Load("Assets/graphics/endpoint.png");
	checkpoint1 = CP_Image_Load("Assets/graphics/bluecheckpoint.png");




	for (y = 0; y < *mapY; y++) {// check for row
		for (x = 0; x < *mapX; x++) {//check for collum

			CP_Settings_ImageMode(CP_POSITION_CENTER);
			CP_Font_Set(CP_Font_Load("Assets/BoldPixels.ttf"));
			CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
			CP_Settings_TextSize(30.f);
			CP_Settings_NoStroke();
			
			xo = (x * *mapS);
			yo = (y * *mapS);

			//SEE LEVELS_VAR FOR TYPE ENUM
			//default background
			CP_Image_Draw(levelbg, (float)xo + *mapS / 2, (float)yo + *mapS / 2, (float)*mapS, (float)*mapS, 255);
			switch (map[y * *mapX + x]) {
			case ground: //playable area
				break;
			case wall: //wall
				CP_Image_Draw(levelwall, (float)xo + *mapS / 2, (float)yo + *mapS / 2, (float)*mapS, (float)*mapS, 255);
				break;
			
			case gate: //lock over playable area
				szX = 100.0f * (*mapS / 100.0f), szY = 100.0f * (*mapS / 100.0f);
				CP_Image_Draw(lock, (float)xo + *mapS / 2, (float)yo + *mapS / 2, szX, szY, 255);
				break;
			case end: //endpoint
				szX = 100.0f * (*mapS / 100.0f), szY = 100.0f * (*mapS / 100.0f);
				CP_Image_Draw(endpoint, (float)xo + *mapS / 2, (float)yo + *mapS / 2, szX, szY, 255);
				//CP_Font_DrawText("END", (xo + *mapS / 2), (yo + *mapS / 2));
				break;
			case checkpoint: //checkpoint
				szX = 100.0f * (*mapS / 100.0f), szY = 100.0f * (*mapS / 100.0f);
				CP_Image_Draw(checkpoint1, (float)xo + *mapS / 2, (float)yo + *mapS / 2, szX, szY, 255);
				break;			
			default://defaults to playable area
				CP_Image_Draw(levelbg, (float)xo + *mapS / 2, (float)yo + *mapS / 2, (float)*mapS, (float)*mapS, 255);
				break;
			}
			
		}
		
	}

}

// ----------------------------------- KEYS -------------------------------- //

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
	float tileS = (float)*mapS;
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

// ----------------------------------- LOCK -------------------------------- //

void drawgate(CP_Vector* gate, int* mapS) {

	float szX = 100.0f * (*mapS / 100.0f), szY = 100.0f * (*mapS / 100.0f);
	lock = CP_Image_Load("Assets/graphics/lock.png");
	CP_Settings_ImageMode(CP_POSITION_CENTER);
	CP_Image_Draw(lock, gate->x, gate->y, szX, szY, 255);
}

// ----------------------------------- ENDPT -------------------------------- //

void drawgend(CP_Vector* end, int* mapS) {

	float szX = 100.0f * (*mapS / 100.0f), szY = 100.0f * (*mapS / 100.0f);
	endpoint = CP_Image_Load("Assets/graphics/endpoint.png");
	CP_Settings_ImageMode(CP_POSITION_CENTER);
	CP_Image_Draw(endpoint, end->x, end->y, szX, szY, 255);
}

// ----------------------------------- CHECKPT -------------------------------- //

void drawcheckpoint(struct Position* end, int* mapS) {
	float szX = 100.0f * (*mapS / 100.0f), szY = 100.0f * (*mapS / 100.0f);
	checkpointtile = CP_Image_Load("Assets/graphics/bluecheckpoint2.png");
	CP_Settings_ImageMode(CP_POSITION_CENTER);
	CP_Image_Draw(checkpointtile, end->x, end->y, szX, szY, 255);
}

// --------------------------------- PORTALS ------------------------------- //

void drawportal(CP_Vector* playerpos, struct Portal port[], int size, int mapS, float* cooldown) {

	//load sprites and size
	float szX = 150.0f * (mapS / 100.0f), szY = 150.0f * (mapS / 100.0f);
	portalpng = CP_Image_Load("Assets/graphics/portal_1.png");
	portalpng2 = CP_Image_Load("Assets/graphics/portal_2.png");
	CP_Settings_ImageMode(CP_POSITION_CENTER);
	//get delta time
	static float totalelapsed = 0.0f;
	float dt = CP_System_GetDt();
	totalelapsed += dt;
	//subtract dt from cooldown if more than 0
	if (*cooldown > 0) *cooldown -= dt;


	//cycles and prints each portal
	for (int i = 0; i < size; i++) {
		//portal animation
		switch ((int)totalelapsed % 4) {
		case 0: CP_Image_Draw(portalpng, port[i].position.x, port[i].position.y, szX, szY, 255); break;
		case 1: CP_Image_Draw(portalpng2, port[i].position.x, port[i].position.y, (0.93f * szX), (0.93f * szY), 255); break;
		case 2: CP_Image_Draw(portalpng, port[i].position.x, port[i].position.y, (0.86f * szX), (0.86f * szY), 255); break;
		case 3: CP_Image_Draw(portalpng2, port[i].position.x, port[i].position.y, (0.93f * szX), (0.93f * szY), 255); break;
		}
		//portal animation
		switch ((int)totalelapsed % 4) {
		case 0: CP_Image_Draw(portalpng, port[i].destination.x, port[i].destination.y, szX, szY, 255); break;
		case 1: CP_Image_Draw(portalpng2, port[i].destination.x, port[i].destination.y, (0.93f * szX), (0.93f * szY), 255); break;
		case 2: CP_Image_Draw(portalpng, port[i].destination.x, port[i].destination.y, (0.86f * szX), (0.86f * szY), 255); break;
		case 3: CP_Image_Draw(portalpng2, port[i].destination.x, port[i].destination.y, (0.93f * szX), (0.93f * szY), 255); break;
		}

		float playerS = 70.0f * (mapS / 100.0f);
		//if cooldown not over, continue
		if (*cooldown > 0) continue;

		//else teleport player to paired portal
		if (collide(playerpos->x, playerpos->y, playerS, playerS, port[i].position.x, port[i].position.y, szX/2, szY/2)) {
			playerpos->x = port[i].destination.x;
			playerpos->y = port[i].destination.y;
		}
		else if (collide(playerpos->x, playerpos->y, playerS, playerS, port[i].destination.x, port[i].destination.y, szX/2, szY/2)) {
			playerpos->x = port[i].position.x;
			playerpos->y = port[i].position.y;
		}
		else continue;
		//sets cooldown to 3 seconds
		(float)*cooldown = 1.5f;
	}
}

// ----------------------------------- ESC MENU -------------------------------- //

int escape(BOOL* isMenu, CP_Vector* playerpos) {
	playeridle = CP_Image_Load("Assets/graphics/player idle.png");
	button = CP_Image_Load("Assets/graphics/mainmenubutton1.png");
	buttonhover = CP_Image_Load("Assets/graphics/mainmenubutton2.png");
	pausebg = CP_Image_Load("Assets/graphics/pausebg.png");
	pausebutton1 = CP_Image_Load("Assets/graphics/pausebutton1.png");
	pausebutton2 = CP_Image_Load("Assets/graphics/pausebutton2.png");

	CP_Image_Draw(pausebutton1, 40, 40, 64, 64, 255);

	if (*isMenu == FALSE) {
		if (IsAreaClicked(40, 40, 64, 64, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
			CP_Image_Draw(pausebutton2, 40, 40, 64, 64, 255);
			if (CP_Input_MouseClicked() == 1) {
				*isMenu = TRUE;
			}
		}
	}


	if (*isMenu == TRUE) {
		CP_Settings_RectMode(CP_POSITION_CENTER);
		myfont = (CP_Font_Load("Assets/BoldPixels.ttf"));
		blur = CP_Color_Create(0, 0, 0, 100);
		grey = CP_Color_Create(180, 180, 180, 255);
		red = CP_Color_Create(255, 0, 0, 255);
		green = CP_Color_Create(0, 255, 0, 255);
		CP_Image_Draw(playeridle, playerpos->x, playerpos->y, 70, 70, 255);
		CP_Settings_Stroke(CP_Color_Create(0, 0, 0, 255));
		CP_Settings_Fill(blur);
		CP_Graphics_DrawRect(800, 450, 1600, 900);
		CP_Settings_NoFill();
		CP_Settings_Fill(grey);
		CP_Graphics_DrawRect(800, 450, 500, 750);
		CP_Image_Draw(pausebg, 800, 450, 500, 750, 255);
		CP_Settings_NoFill();

		CP_Image_Draw(button, 800, 300, 375, 150, 255);
		
		CP_Image_Draw(button, 800, 600, 375, 150, 255);

		CP_Settings_NoFill();
		CP_Settings_NoStroke();


		if (IsAreaClicked(800, 300, 375, 150, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
			CP_Image_Draw(buttonhover, 800, 300, 375, 150, 255);
			if (CP_Input_MouseClicked() == 1) {
				*isMenu = FALSE;
			}
		}

		if (IsAreaClicked(800, 600, 375, 150, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
			CP_Image_Draw(buttonhover, 800, 600, 375, 150, 255);
			if (CP_Input_MouseClicked() == 1) {
				*isMenu = FALSE;
				return 1;
			}
		}

		//CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_LEFT, CP_TEXT_ALIGN_V_BASELINE);
		CP_Settings_TextSize(45.0f);
		CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
		CP_Font_DrawText("Back to Level", 800, 310);
		CP_Font_DrawText("Give Up", 800, 610);
		CP_Settings_NoFill();

		if (CP_Input_KeyTriggered(KEY_ESCAPE) || CP_Input_KeyTriggered(KEY_Q)) {
			*isMenu = FALSE;
		}
	}
	else if (*isMenu == FALSE) {
		if (CP_Input_KeyTriggered(KEY_ESCAPE) || CP_Input_KeyTriggered(KEY_Q)) {
			*isMenu = TRUE;
		}
	}

	return 0;
}

// ----------------------------------- COMPUTATION -------------------------------- //

//general collision function [ INTERNAL FUNCTION ]
int collide(float ax, float ay, float asizex, float asizey, float bx, float by, float bsizex, float bsizey) {
	//determine left right up down limit for A
	int aleft, aright, aup, adown;
	aleft  = (int)(ax - (asizex / 2.0f));
	aright = (int)(ax + (asizex / 2.0f));
	aup    = (int)(ay - (asizex / 2.0f));
	adown  = (int)(ay + (asizex / 2.0f));
	//determine left right up down limit for B
	int bleft, bright, bup, bdown;
	bleft  = (int)(bx - (bsizex / 2.0f));
	bright = (int)(bx + (bsizex / 2.0f));
	bup    = (int)(by - (bsizex / 2.0f));
	bdown  = (int)(by + (bsizex / 2.0f));

	//booleans to check for intersection in separate coords
	int intersectx, intersecty;
	intersectx = (bleft < aleft && aleft < bright) || (bleft < aright && aright < bright);
	intersecty = (bup < aup && aup < bdown) || (bup < adown && adown < bdown);

	if (intersectx && intersecty) return 1;
	return 0;
}

//TO BE DELETED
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

//TO BE DELETED
void drawportalkey(struct Position* key, int* mapS) {
	float szX = 50.0f * (*mapS / 100.0f), szY = 50.0f * (*mapS / 100.0f);
	CP_Color turquoise = CP_Color_Create(48, 213, 200, 255);

	CP_Settings_Fill(turquoise);
	CP_Settings_RectMode(CP_POSITION_CENTER);
	CP_Graphics_DrawRect(key->x, key->y, szX, szY);
}

//TO BE DELETED
void drawkey(CP_Vector* key, int* mapS) {

	float szX = 75.0f * (*mapS / 100.0f), szY = 75.0f * (*mapS / 100.0f);
	keypng = CP_Image_Load("Assets/graphics/key.png");
	CP_Settings_ImageMode(CP_POSITION_CENTER);
	CP_Image_Draw(keypng, key->x, key->y, szX, szY, 255);
}

