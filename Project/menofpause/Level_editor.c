// -----------------------------Gloomy's Escape----------------------------- //
// File:	Level_editor.c
// Authors:	[Men of Pause]
// Brief:	This file contains Level editor
// 
// ------------------------------------------------------------------------- //

// ------INCLUDE FILES------------------------------------------------------ //
#include "cprocessing.h"
#include "control.h"
#include "enemy.h"
#include "Levels.h"
#include "Levels_Var.h"
#include <stdio.h>
#include <stdlib.h>

// Global Variables (only used in file)
CP_Vector wallbutton ,userbutton,gatebutton,keybutton,enemybutton,checkpointbutton, portalbutton,endbutton;
CP_Image bg, savehover,savebutton;

int numberstate;
int amountlimit[5];
/*
amountlimit[0] player limit;
amountlimit[1] portal count;
amountlimit[2] key limit;
amountlimit[3] gate limit;
amountlimit[4] exit limit;
*/
float mapSe;
float buttonsize;
int angle;
int portalid;
int deletedportal;
int loaded;
int enemyXm;
int enemyYm;
int save;

// ~ Brief:	Create button to select Objects
void eButton(int type,CP_Color buttonC, CP_Color textC, CP_Color outline, CP_Vector position, float size, char const* text) {
	// Changes outline of button if its selected
	CP_Settings_TextSize(20.0f);
	CP_Settings_StrokeWeight(4.0);
	if (numberstate == type) {
		CP_Settings_Stroke(textC);
	}
	else {
		CP_Settings_Stroke(outline);
	}
	// Draw button
	CP_Settings_Fill(buttonC);
	CP_Graphics_DrawRect(position.x, position.y, size, size); //easy button
	CP_Settings_NoFill();

	// Write text of button (name of selected object
	CP_Settings_Fill(textC);
	CP_Font_DrawText(text, position.x, position.y - 30);
	CP_Settings_NoFill();
}

// ~ Brief:	Changes array info used to make levels
void mapedit(int map[], int *mapX, int *mapY, float *mapS,int *num) {
	// create variables used to find location of object in array
	int x = 0, y = 0;

	//changes which object is selected depending of key pressed
	if (CP_Input_KeyTriggered(KEY_1)) {
		*num = wall;
	}
	if (CP_Input_KeyTriggered(KEY_2)) {
		*num = user;
	}
	if (CP_Input_KeyTriggered(KEY_3)) {
		*num = gate;
	}
	if (CP_Input_KeyTriggered(KEY_4)) {
		*num = key;
	}
	if (CP_Input_KeyTriggered(KEY_5)) {
		*num = enemy;
	}
	if (CP_Input_KeyTriggered(KEY_6)) {
		*num = checkpoint;
	}
	if (CP_Input_KeyTriggered(KEY_7)) {
		*num = portal;
	}
	if (CP_Input_KeyTriggered(KEY_8)) {
		*num = end;
	}

	// checks the mouse location and assign x and y for finding index, only use in available area
	if ((CP_Input_GetMouseX() >= *mapS && CP_Input_GetMouseX() <= ((*mapS * *mapX)- *mapS)) && (CP_Input_GetMouseY() >= *mapS && CP_Input_GetMouseY() <= ((*mapS * *mapY))- *mapS)) {
		x = (int)CP_Input_GetMouseX() / (int)*mapS;
		y = (int)CP_Input_GetMouseY() / (int)*mapS;
	}
	else {
		x = -1;
		y = -1;
	}
	

	// Checks if mouse is within placeble area and changes values according to selected entities
	if ((y** mapX + x)>=0){
		// Change value of array to enum ground
		if (CP_Input_MouseTriggered(MOUSE_BUTTON_RIGHT) || CP_Input_MouseDragged(MOUSE_BUTTON_RIGHT)) {
			if (map[(y * *mapX + x)] == key) {
				amountlimit[2] = 0;
			}
			if (map[(y * *mapX + x)] == gate) {
				amountlimit[3] = 0;
			}
			if (map[(y * *mapX + x)] == end) {
				amountlimit[4] = 0;
			}
			if (map[(y * *mapX + x)] == user) {
				amountlimit[0] = 0;
			}
			if (map[(y * *mapX + x)] / 100 == portal) {
			//Can only remove most recent pair of portals
				if (amountlimit[1] % 2 == 0) {
					if ((map[(y * *mapX + x)] % 100) > ((amountlimit[1] / 2) - 2)) {
						--amountlimit[1];
						map[(y * *mapX + x)] = ground;
					}
				}
				else {
					if ((map[(y * *mapX + x)] % 100) > ((amountlimit[1] / 2) - 1)) {
						--amountlimit[1];
						map[(y * *mapX + x)] = ground;
					}
				}
			}
			else {
				map[(y * *mapX + x)] = ground;
			}
		}

		// Change value of array to enum wall
		if (*num == wall) {
			if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT) || CP_Input_MouseDragged(MOUSE_BUTTON_LEFT)) {
				if (map[(y * *mapX + x)] == key) {
					amountlimit[2] = 0;
				}
				if (map[(y * *mapX + x)] == gate) {
					amountlimit[3] = 0;
				}
				if (map[(y * *mapX + x)] == end) {
					amountlimit[4] = 0;
				}
				if (map[(y * *mapX + x)] == user) {
					amountlimit[0] = 0;
				}
				if (map[(y * *mapX + x)] / 100 == portal) {
					//Can only remove most recent pair of portals
					if (amountlimit[1] % 2 == 0) {
						if ((map[(y * *mapX + x)] % 100) > ((amountlimit[1] / 2) - 2)) {
							--amountlimit[1];
							map[(y * *mapX + x)] = wall;
						}
					}
					else {
						if ((map[(y * *mapX + x)] % 100) > ((amountlimit[1] / 2) - 1)) {
							--amountlimit[1];
							map[(y * *mapX + x)] = wall;
						}
					}
				}
				else {
					map[(y * *mapX + x)] = wall;
				}
			}
		}
		// Change value of array to enum user
		if (*num == user) {
			if ((amountlimit[0] == 0) && (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT) || CP_Input_MouseDragged(MOUSE_BUTTON_LEFT))) {
				if (map[(y * *mapX + x)] == key) {
					amountlimit[2] = 0;
				}
				if (map[(y * *mapX + x)] == gate) {
					amountlimit[3] = 0;
				}
				if (map[(y * *mapX + x)] == end) {
					amountlimit[4] = 0;
				}
				if (map[(y * *mapX + x)] / 100 == portal) {
					//Can only remove most recent pair of portals
					if (amountlimit[1] % 2 == 0) {
						if ((map[(y * *mapX + x)] % 100) > ((amountlimit[1] / 2) - 2)) {
							--amountlimit[1];
							amountlimit[0] += 1;
							map[(y * *mapX + x)] = user;
						}
					}
				}
				else {
					amountlimit[0] += 1;
					map[(y * *mapX + x)] = user;
				}
			}
		}
		// Change value of array to enum gate
		if (*num == gate) {
			if ((amountlimit[3] == 0) && (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT) || CP_Input_MouseDragged(MOUSE_BUTTON_LEFT))) {
				if (map[(y * *mapX + x)] == key) {
					amountlimit[2] = 0;
				}
				if (map[(y * *mapX + x)] == gate) {
					amountlimit[3] = 0;
				}
				if (map[(y * *mapX + x)] == end) {
					amountlimit[4] = 0;
				}
				if (map[(y * *mapX + x)] == user) {
					amountlimit[0] = 0;
				}
				if (map[(y * *mapX + x)] / 100 == portal) {
					--amountlimit[1];
				}
				if (map[(y * *mapX + x)] / 100 == portal) {
					//Can only remove most recent pair of portals
					if (amountlimit[1] % 2 == 0) {
						if ((map[(y * *mapX + x)] % 100) > ((amountlimit[1] / 2) - 2)) {
							--amountlimit[1];
							amountlimit[3] += 1;
							map[(y * *mapX + x)] = gate;
						}
					}
				}
				else {
					amountlimit[3] += 1;
					map[(y * *mapX + x)] = gate;
				}
			}
		}
		// Change value of array to enum key
		if (*num == key) {
			if ((amountlimit[2] == 0) && (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT) || CP_Input_MouseDragged(MOUSE_BUTTON_LEFT))) {
				if (map[(y * *mapX + x)] == end) {
					amountlimit[4] = 0;
				}
				if (map[(y * *mapX + x)] == gate) {
					amountlimit[3] = 0;
				}
				if (map[(y * *mapX + x)] == user) {
					amountlimit[0] = 0;
				}
				if (map[(y * *mapX + x)] / 100 == portal) {
					//Can only remove most recent pair of portals
					if (amountlimit[1] % 2 == 0) {
						if ((map[(y * *mapX + x)] % 100) > ((amountlimit[1] / 2) - 2)) {
							--amountlimit[1];
							amountlimit[2] += 1;
							map[(y * *mapX + x)] = key;
						}
					}
				}
				else {
					amountlimit[2] += 1;
					map[(y * *mapX + x)] = key;
				}
			}
		}
		// Change value of array to enum enemy
		if (*num == enemy) {
			if ((CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT) || CP_Input_MouseDragged(MOUSE_BUTTON_LEFT))) {
				if (map[(y * *mapX + x)] == key) {
					amountlimit[2] = 0;
				}
				if (map[(y * *mapX + x)] == gate) {
					amountlimit[3] = 0;
				}
				if (map[(y * *mapX + x)] == end) {
					amountlimit[4] = 0;
				}
				if (map[(y * *mapX + x)] == user) {
					amountlimit[0] = 0;
				}
				//uses angle to get values for enemy function(dictate how the enemy will move)
				if (angle == 0) {
					enemyXm = 3;
					enemyYm = 1;
				}
				if (angle == 45) {
					enemyXm = 0;
					enemyYm = 1;
				}
				if (angle == 90) {
					enemyXm = 0;
					enemyYm = 3;
				}
				if (angle == 135) {
					enemyXm = 0;
					enemyYm = 0;
				}
				if (angle == 180) {
					enemyXm = 3;
					enemyYm = 0;
				}
				if (angle == 225) {
					enemyXm = 1;
					enemyYm = 0;
				}
				if (angle == 270) {
					enemyXm = 1;
					enemyYm = 3;
				}
				if (angle == 315) {
					enemyXm = 1;
					enemyYm = 1;
				}
				if (map[(y * *mapX + x)] / 100 == portal) {
					//Can only remove most recent pair of portals
					if (amountlimit[1] % 2 == 0) {
						if ((map[(y * *mapX + x)] % 100) > ((amountlimit[1] / 2) - 2)) {
							--amountlimit[1];
							map[(y * *mapX + x)] = (enemy * 100) + (enemyXm * 10) + (enemyYm * 1);
						}
					}
					else {
						if ((map[(y * *mapX + x)] % 100) > ((amountlimit[1] / 2) - 1)) {
							--amountlimit[1];
							map[(y * *mapX + x)] = (enemy * 100) + (enemyXm * 10) + (enemyYm * 1);
						}
					}
				}
				else {
					map[(y * *mapX + x)] = (enemy * 100) + (enemyXm * 10) + (enemyYm * 1);
				}
			}
		}
		// Change value of array to enum checkpoint
		if (*num == checkpoint) {
			if ((CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT) || CP_Input_MouseDragged(MOUSE_BUTTON_LEFT))) {
				if (map[(y * *mapX + x)] == key) {
					amountlimit[2] = 0;
				}
				if (map[(y * *mapX + x)] == end) {
					amountlimit[4] = 0;
				}
				if (map[(y * *mapX + x)] == gate) {
					amountlimit[3] = 0;
				}
				if (map[(y * *mapX + x)] == user) {
					amountlimit[0] = 0;
				}
				if (map[(y * *mapX + x)] / 100 == portal) {
					//Can only remove most recent pair of portals
					if (amountlimit[1] % 2 == 0) {
						if ((map[(y * *mapX + x)] % 100) > ((amountlimit[1] / 2) - 2)) {
							--amountlimit[1];
							map[(y * *mapX + x)] = checkpoint;
						}
					}
					else {
						if ((map[(y * *mapX + x)] % 100) > ((amountlimit[1] / 2) - 1)) {
							--amountlimit[1];
							map[(y * *mapX + x)] = checkpoint;
						}
					}
				}
				else {
					map[(y * *mapX + x)] = checkpoint;
				}
			}
		}
		// Change value of array to enum portal
		if (*num == portal) {
			if ((CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT) || CP_Input_MouseDragged(MOUSE_BUTTON_LEFT))) {
				if (map[(y * *mapX + x)] == key) {
					amountlimit[2] = 0;
				}
				if (map[(y * *mapX + x)] == gate) {
					amountlimit[3] = 0;
				}
				if (map[(y * *mapX + x)] == end) {
					amountlimit[4] = 0;
				}
				if (map[(y * *mapX + x)] == user) {
					amountlimit[0] = 0;
				}
				if (map[(y * *mapX + x)] / 100 == portal) {
					amountlimit[1] = amountlimit[1];
				}
				else {
					map[(y * *mapX + x)] = (portal * 100) + (amountlimit[1] / 2);
					++amountlimit[1];

				}
			}
		}
		// Change value of array to enum end
		if (*num == end) {
			if ((amountlimit[4] == 0) && (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT) || CP_Input_MouseDragged(MOUSE_BUTTON_LEFT))) {
				if (map[(y * *mapX + x)] == key) {
					amountlimit[2] = 0;
				}
				if (map[(y * *mapX + x)] == gate) {
					amountlimit[3] = 0;
				}
				if (map[(y * *mapX + x)] == user) {
					amountlimit[0] = 0;
				}
				if (map[(y * *mapX + x)] / 100 == portal) {
					//Can only remove most recent pair of portals
					if (amountlimit[1] % 2 == 0) {
						if ((map[(y * *mapX + x)] % 100) > ((amountlimit[1] / 2) - 2)) {
							--amountlimit[1];
							amountlimit[4] += 1;
							map[(y * *mapX + x)] = end;
						}
					}
				}
				else {
					amountlimit[4] += 1;
					map[(y * *mapX + x)] = end;
				}
			}
		}
	}
}

// ~ Brief:	Draw the map 
void drawmapstroke(int map[], int* mapX, int* mapY, float* mapS) {
	// initialize values
	int x, y;
	float xo, yo;
	int temp;
	// initialize Colors
	CP_Color white = CP_Color_Create(255, 255, 255, 255);
	CP_Color grey = CP_Color_Create(125, 125, 125, 255);
	CP_Color blue = CP_Color_Create(0, 100, 255, 255);
	CP_Color yellow = CP_Color_Create(255, 255, 0, 255);
	CP_Color gold = CP_Color_Create(255, 215, 0, 255);
	CP_Color red = CP_Color_Create(255, 50, 0, 255);
	CP_Color offgreen = CP_Color_Create(0, 200, 100, 255);
	CP_Color turquoise = CP_Color_Create(48, 213, 200, 255);
	CP_Color green = CP_Color_Create(0, 255, 0, 255);
	CP_Color black = CP_Color_Create(0, 0, 0, 255);


	for (y = 0; y < *mapY; y++) {//		Cycles thru Row
		for (x = 0; x < *mapX; x++) {//	Cycles thru Column
			temp = (map[(y * *mapX + x)] > 10)? ((map[(y * *mapX + x)])/100): map[(y * *mapX + x)];
			switch (temp) {	
			case ground:
				CP_Settings_Fill(grey);   //ground
				xo = (x * *mapS);
				yo = (y * *mapS);
				CP_Settings_RectMode(CP_POSITION_CENTER);
				CP_Settings_Stroke(black);
				CP_Graphics_DrawRect(xo + *mapS / 2.0f, yo + *mapS / 2.0f, *mapS, *mapS);
				break;
			case wall:
				CP_Settings_Fill(white);  //wall
				xo = (x * *mapS);
				yo = (y * *mapS);
				CP_Settings_RectMode(CP_POSITION_CENTER);
				CP_Settings_Stroke(black);
				CP_Graphics_DrawRect(xo + *mapS / 2, yo + *mapS / 2, *mapS, *mapS);
				break;
			case user:
				CP_Settings_Fill(blue);   //user
				xo = (x * *mapS);
				yo = (y * *mapS);
				CP_Settings_RectMode(CP_POSITION_CENTER);
				CP_Settings_Stroke(black);
				CP_Graphics_DrawRect(xo + *mapS / 2, yo + *mapS / 2, *mapS, *mapS);
				break;
			case gate:
				CP_Settings_Fill(gold);   //gate
				xo = (x * *mapS);
				yo = (y * *mapS);
				CP_Settings_RectMode(CP_POSITION_CENTER);
				CP_Settings_Stroke(black);
				CP_Graphics_DrawRect(xo + *mapS / 2, yo + *mapS / 2, *mapS, *mapS);
				break;
			case key:
				CP_Settings_Fill(yellow); //key
				xo = (x * *mapS);
				yo = (y * *mapS);
				CP_Settings_RectMode(CP_POSITION_CENTER);
				CP_Settings_Stroke(black);
				CP_Graphics_DrawRect(xo + *mapS / 2, yo + *mapS / 2, *mapS, *mapS);
				break;
			case enemy:
				CP_Settings_Fill(red);    //enemy
				xo = (x * *mapS);
				yo = (y * *mapS);
				CP_Settings_RectMode(CP_POSITION_CENTER);
				CP_Settings_Stroke(black);
				CP_Graphics_DrawRect(xo + *mapS / 2, yo + *mapS / 2, *mapS, *mapS);

				//Show direction of enmey movement
				float smallangle;
				int Mx= ((map[(y * *mapX + x)]) % 100) / 10;
				int My= ((map[(y * *mapX + x)]) % 100) % 10;
				if (Mx==3 && My==1) {
					smallangle =0;
				}
				if (Mx == 0 && My == 1) {
					smallangle = 45.0f;
				}
				if (Mx == 0 && My == 3) {
					smallangle = 90.0f;
				}
				if (Mx == 0 && My == 0) {
					smallangle =135.0f;
				}
				if (Mx == 3 && My == 0) {
					smallangle = 180.0f;
				}
				if (Mx == 1 && My == 0) {
					smallangle = 225.0f;
				}
				if (Mx == 1 && My == 3) {
					smallangle = 270.0f;
				}
				if (Mx == 1 && My == 1) {
					smallangle = 315.0f;
				}

				//Draw enemy movement direction (triangle on tile)
				float trix = xo + *mapS / 2;
				float triy = yo + *mapS / 2;
				CP_Settings_Stroke(black);
				CP_Settings_Fill(black);
				CP_Graphics_DrawTriangleAdvanced(trix, triy - ((*mapS / 10.0f)*4.0f), trix - (*mapS / 4.0f), triy + ((*mapS /10.0f) * 2.0f), trix + (*mapS / 4.0f), triy + ((*mapS / 10.0f) * 2.0f), smallangle);
				break;
			case checkpoint:
				CP_Settings_Fill(offgreen);  //end
				xo = (x * *mapS);
				yo = (y * *mapS);
				CP_Settings_RectMode(CP_POSITION_CENTER);
				CP_Settings_Stroke(black);
				CP_Graphics_DrawRect(xo + *mapS / 2, yo + *mapS / 2, *mapS, *mapS);
				break;
			case portal:
				CP_Settings_Fill(turquoise);  //portal
				xo = (x * *mapS);
				yo = (y * *mapS);
				CP_Settings_RectMode(CP_POSITION_CENTER);
				CP_Settings_Stroke(black);
				CP_Graphics_DrawRect(xo + *mapS / 2, yo + *mapS / 2, *mapS, *mapS);

				// write the portal index
				int id = ((map[(y * *mapX + x)]) % 100);
				char idtext[16] = { 0 };
				CP_Settings_TextSize(20.0f);
				sprintf_s(idtext, 16, "%d", id);
				CP_Settings_Fill(black);
				CP_Font_DrawText(idtext, xo + *mapS / 2, yo + *mapS / 2);
				break;
			case end:
				CP_Settings_Fill(green);  //end
				xo = (x * *mapS);
				yo = (y * *mapS);
				CP_Settings_RectMode(CP_POSITION_CENTER);
				CP_Settings_Stroke(black);
				CP_Graphics_DrawRect(xo + *mapS / 2, yo + *mapS / 2, *mapS, *mapS);
				break;
			default:
				CP_Settings_Fill(grey);  //defalut is ground
				xo = (x * *mapS);
				yo = (y * *mapS);
				CP_Settings_RectMode(CP_POSITION_CENTER);
				CP_Settings_Fill(black);
				CP_Graphics_DrawRect(xo + *mapS / 2, yo + *mapS / 2, *mapS, *mapS);
				break;
			}	
		}
	}
}

void Level_editor_Init(void) {
	// initialize values
	bg = CP_Image_Load("Assets/graphics/walltexture.png");
	int x = 0, y = 0;
	mapX = 1600/mapS;
	mapY = 900/mapS; 
	mapSe = ((float)mapS)*0.9f;
	buttonsize = 100;
	angle = 0;
	portalid = 0;
	deletedportal = 0;
	numberstate = wall;
	amountlimit[0] = 0;
	amountlimit[1] = 0;
	amountlimit[2] = 0;
	amountlimit[3] = 0;
	amountlimit[4] = 0;
	loaded = 0;
	save = 0;
	float fullsreenx = 1600.0f;
	float fullsreeny = 900.0f;
	float buttonscale = 0.08f;
	float buttongap = 0.12f;

	//Makes a border for the map (tiles unable to change)
	for (y = 0; y < mapY; y++) {
		if (y == 0 || y == mapY - 1) {
			for (x = 0; x < mapX; x++) {
				map[(y * mapX + x)] = wall;
			}
		}
		else {
			for (x = 0; x < mapX; x++) {
				if (x == 0 || x == mapX - 1) {
					map[(y * mapX + x)] = wall;
				}
				else {
					map[(y * mapX + x)] = ground;
				}
			}
		}
	}

	//Set font and Background
	CP_Font_Set(CP_Font_Load("Assets/BoldPixels.ttf"));
	CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER, CP_TEXT_ALIGN_V_BASELINE);
	bg = CP_Image_Load("Assets/graphics/mainmenubg.png");
	savebutton = CP_Image_Load("Assets/graphics/mainmenubutton1.png");
	savehover = CP_Image_Load("Assets/graphics/mainmenubutton2.png");

	//Set coordinates of Buttons
	wallbutton = CP_Vector_Set(fullsreenx * 0.95f, fullsreeny * buttonscale); //wall
	userbutton = CP_Vector_Set(fullsreenx * 0.95f, fullsreeny * (buttonscale+ buttongap)); //player
	gatebutton = CP_Vector_Set(fullsreenx * 0.95f, fullsreeny * (buttonscale + (buttongap *2.0f))); // gate
	keybutton = CP_Vector_Set(fullsreenx * 0.95f, fullsreeny * (buttonscale + (buttongap * 3.0f))); // key
	enemybutton = CP_Vector_Set(fullsreenx * 0.95f, fullsreeny * (buttonscale + (buttongap * 4.0f))); // enemy
	checkpointbutton = CP_Vector_Set(fullsreenx * 0.95f, fullsreeny * (buttonscale + (buttongap * 5.0f))); // checkpoint
	portalbutton = CP_Vector_Set(fullsreenx * 0.95f, fullsreeny * (buttonscale + (buttongap * 6.0f))); //portal
	endbutton = CP_Vector_Set(fullsreenx * 0.95f, fullsreeny * (buttonscale + (buttongap * 7.0f))); // exit

}

void Level_editor_Update(void) {
	// initialize variable
	int x = 0, y = 0;
	char counttext[16] = { 0 };
	CP_Image_Draw(bg, 800.0f, 450.0f, (float)CP_Image_GetWidth(bg), (float)CP_Image_GetHeight(bg), 255);

	// initialize Colors
	CP_Color white = CP_Color_Create(255, 255, 255, 255);
	CP_Color outline = CP_Color_Create(200, 200, 200, 255);
	CP_Color blue = CP_Color_Create(0, 100, 255, 255);
	CP_Color yellow = CP_Color_Create(255, 255, 0, 255);
	CP_Color gold = CP_Color_Create(255, 215, 0, 255);
	CP_Color red = CP_Color_Create(255, 50, 0, 255);
	CP_Color green = CP_Color_Create(0, 255, 0, 255);
	CP_Color offgreen = CP_Color_Create(0, 200, 100, 255);
	CP_Color turquoise = CP_Color_Create(48, 213, 200, 255);
	CP_Color black = CP_Color_Create(0, 0, 0, 255);

	if (save == 0) {
		// load previouly created map 
		if (CP_Input_KeyDown(KEY_R) && loaded == 0) {
			int Rx = 0;
			int Ry = 0;
			FILE* mapfile = fopen(mapfilename, "r");
			fread(map, sizeof(int), MAX_MAP_SIZE, mapfile);
			fclose(mapfile);

			//Checks how many entities are in the map after loading
			for (Ry = 0; Ry < mapY; Ry++) {
				for (Rx = 0; Rx < mapX; Rx++) {
					if (map[(Ry * mapX + Rx)] == user) {
						++amountlimit[0];
					}
					if (map[(Ry * mapX + Rx)] / 100 == portal) {
						++amountlimit[1];
					}
					if (map[(Ry * mapX + Rx)] == key) {
						++amountlimit[2];
					}
					if (map[(Ry * mapX + Rx)] == gate) {
						++amountlimit[3];
					}
					if (map[(Ry * mapX + Rx)] == end) {
						++amountlimit[4];
					}
				}
			}
			loaded = 1;
		}

		CP_Image_Draw(bg, 0.f, 0.f, (float)CP_Image_GetWidth(bg), (float)CP_Image_GetHeight(bg), 255);
		CP_Settings_StrokeWeight(1.0);
		mapedit(map, &mapX, &mapY, &mapSe, &numberstate);
		drawmapstroke(map, &mapX, &mapY, &mapSe);

		//Check if buttons on screen are clicked and changes the selection state to that entity) 
		if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT)) {
			if (IsAreaClicked(wallbutton.x, wallbutton.y, buttonsize, buttonsize, (float)CP_Input_GetMouseX(), (float)CP_Input_GetMouseY()) == 1) {
				numberstate = wall;
			}
			if (IsAreaClicked(userbutton.x, userbutton.y, buttonsize, buttonsize, (float)CP_Input_GetMouseX(), (float)CP_Input_GetMouseY()) == 1) {
				numberstate = user;
			}
			if (IsAreaClicked(gatebutton.x, gatebutton.y, buttonsize, buttonsize, (float)CP_Input_GetMouseX(), (float)CP_Input_GetMouseY()) == 1) {
				numberstate = gate;
			}
			if (IsAreaClicked(keybutton.x, keybutton.y, buttonsize, buttonsize, (float)CP_Input_GetMouseX(), (float)CP_Input_GetMouseY()) == 1) {
				numberstate = key;
			}
			if (IsAreaClicked(enemybutton.x, enemybutton.y, buttonsize, buttonsize, (float)CP_Input_GetMouseX(), (float)CP_Input_GetMouseY()) == 1) {
				numberstate = enemy;
				angle += 45;
				if (angle >= 360) {
					angle = 0;
				}
			}
			if (IsAreaClicked(checkpointbutton.x, checkpointbutton.y, buttonsize, buttonsize, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
				numberstate = checkpoint;
			}
			if (IsAreaClicked(portalbutton.x, portalbutton.y, buttonsize, buttonsize, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
				numberstate = portal;
			}
			if (IsAreaClicked(endbutton.x, endbutton.y, buttonsize, buttonsize, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
				numberstate = end;
			}
		}

		//Draw buttons
		CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER, CP_TEXT_ALIGN_V_BASELINE);
		eButton(wall, white, black, outline, wallbutton, buttonsize, "wall");
		eButton(user, blue, black, outline, userbutton, buttonsize, "player");
		eButton(gate, gold, black, outline, gatebutton, buttonsize, "gate");
		eButton(key, yellow, black, outline, keybutton, buttonsize, "key");
		eButton(enemy, red, black, outline, enemybutton, buttonsize, "enemy");
		eButton(checkpoint, offgreen, black, outline, checkpointbutton, buttonsize, "checkpoint");
		eButton(portal, turquoise, black, outline, portalbutton, buttonsize, "portal");
		eButton(end, green, black, outline, endbutton, buttonsize, "end");

		//Draw direction of enemy movement
		CP_Settings_NoStroke();
		CP_Settings_Fill(black);
		CP_Graphics_DrawTriangleAdvanced(enemybutton.x, (enemybutton.y + 10.0f) - 30.0f, enemybutton.x - 20.0f, (enemybutton.y + 10.0f) + 15.0f, enemybutton.x + 20.0f, (enemybutton.y + 10.0f) + 15.0f, (float)angle);

		//Write number of specific entities
		CP_Settings_TextSize(40.0f);
		sprintf_s(counttext, 16, "%d/1", amountlimit[0]);
		CP_Settings_Fill(black);
		CP_Font_DrawText(counttext, userbutton.x, userbutton.y);

		sprintf_s(counttext, 16, "%d", amountlimit[1]);
		CP_Settings_Fill(black);
		CP_Font_DrawText(counttext, portalbutton.x, portalbutton.y);

		sprintf_s(counttext, 16, "%d/1", amountlimit[2]);
		CP_Settings_Fill(black);
		CP_Font_DrawText(counttext, keybutton.x, keybutton.y);

		sprintf_s(counttext, 16, "%d/1", amountlimit[3]);
		CP_Settings_Fill(black);
		CP_Font_DrawText(counttext, gatebutton.x, gatebutton.y);

		sprintf_s(counttext, 16, "%d/1", amountlimit[4]);
		CP_Settings_Fill(black);
		CP_Font_DrawText(counttext, endbutton.x, endbutton.y);

		//Draw infomation select
		CP_Settings_Fill(outline);
		CP_Graphics_DrawRect(45, 855, 80, 80);
		CP_Settings_NoFill();

		CP_Settings_Fill(black);
		CP_Font_DrawText("i", 47, 858);

		CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_LEFT, CP_TEXT_ALIGN_V_BASELINE);
		CP_Settings_Fill(white);
		CP_Font_DrawText("<-- Hover over for information", 100, 858);


		//Draw instructions
		if (IsAreaClicked(45, 855, 80, 80, (float)CP_Input_GetMouseX(), (float)CP_Input_GetMouseY()) == 1) {
			CP_Settings_Fill(CP_Color_Create(200, 200, 200, 230));
			CP_Graphics_DrawRect(800, 450, 1270, 855);
			CP_Settings_NoFill();
			CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_RIGHT, CP_TEXT_ALIGN_V_BASELINE);

			CP_Settings_TextSize(25.0f);

			CP_Settings_Fill(red);
			CP_Font_DrawText("WARNING FOR PORTALS: only remove most recently placed pair of portals", 1420, portalbutton.y + 40);
			CP_Settings_NoFill();

			CP_Settings_TextSize(30.0f);
			CP_Settings_Fill(black);
			CP_Font_DrawText("Press 1 or click here to put walls ->", 1420, wallbutton.y);

			CP_Settings_Fill(black);
			CP_Font_DrawText("Press 2 or click here to put players ->", 1420, userbutton.y);

			CP_Settings_Fill(black);
			CP_Font_DrawText("Press 3 or click here to put gate ->", 1420, gatebutton.y);

			CP_Settings_Fill(black);
			CP_Font_DrawText("Press 4 or click here to put key ->", 1420, keybutton.y);

			CP_Settings_Fill(black);
			CP_Font_DrawText("Press 5 or click here to put enemy ->", 1420, enemybutton.y);

			CP_Settings_Fill(black);
			CP_Font_DrawText("Press 6 or click here to put portal ->", 1420, portalbutton.y);

			CP_Settings_Fill(black);
			CP_Font_DrawText("Press 7 or click here to put checkpoint ->", 1420, checkpointbutton.y);

			CP_Settings_Fill(black);
			CP_Font_DrawText("Press 8 or click here to put exit ->", 1420, endbutton.y);

			CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_LEFT, CP_TEXT_ALIGN_V_BASELINE);
			CP_Settings_Fill(black);
			CP_Font_DrawText("Right-click to delete, Left-click to place selcted", 195, wallbutton.y);

			CP_Settings_Fill(black);
			CP_Font_DrawText("Press S to save", 195, userbutton.y);

			CP_Settings_Fill(black);
			CP_Font_DrawText("Press Q to quit", 195, gatebutton.y);

			CP_Settings_Fill(black);
			CP_Font_DrawText("Press R to load previously made level", 195, keybutton.y);
		}
	}
	else {
		CP_Settings_StrokeWeight(1.0);
		drawmapstroke(map, &mapX, &mapY, &mapSe);

		CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER, CP_TEXT_ALIGN_V_BASELINE);
		eButton(wall, white, black, outline, wallbutton, buttonsize, "wall");
		eButton(user, blue, black, outline, userbutton, buttonsize, "player");
		eButton(gate, gold, black, outline, gatebutton, buttonsize, "gate");
		eButton(key, yellow, black, outline, keybutton, buttonsize, "key");
		eButton(enemy, red, black, outline, enemybutton, buttonsize, "enemy");
		eButton(checkpoint, offgreen, black, outline, checkpointbutton, buttonsize, "checkpoint");
		eButton(portal, turquoise, black, outline, portalbutton, buttonsize, "portal");
		eButton(end, green, black, outline, endbutton, buttonsize, "end");

		//Draw direction of enemy movement
		CP_Settings_NoStroke();
		CP_Settings_Fill(black);
		CP_Graphics_DrawTriangleAdvanced(enemybutton.x, (enemybutton.y + 10.0f) - 30.0f, enemybutton.x - 20.0f, (enemybutton.y + 10.0f) + 15.0f, enemybutton.x + 20.0f, (enemybutton.y + 10.0f) + 15.0f, (float)angle);

		//Write number of specific entities
		CP_Settings_TextSize(40.0f);
		sprintf_s(counttext, 16, "%d/1", amountlimit[0]);
		CP_Settings_Fill(black);
		CP_Font_DrawText(counttext, userbutton.x, userbutton.y);

		sprintf_s(counttext, 16, "%d", amountlimit[1]);
		CP_Settings_Fill(black);
		CP_Font_DrawText(counttext, portalbutton.x, portalbutton.y);

		sprintf_s(counttext, 16, "%d/1", amountlimit[2]);
		CP_Settings_Fill(black);
		CP_Font_DrawText(counttext, keybutton.x, keybutton.y);

		sprintf_s(counttext, 16, "%d/1", amountlimit[3]);
		CP_Settings_Fill(black);
		CP_Font_DrawText(counttext, gatebutton.x, gatebutton.y);

		sprintf_s(counttext, 16, "%d/1", amountlimit[4]);
		CP_Settings_Fill(black);
		CP_Font_DrawText(counttext, endbutton.x, endbutton.y);

		//Draw infomation select
		CP_Settings_Fill(outline);
		CP_Graphics_DrawRect(45, 855, 80, 80);
		CP_Settings_NoFill();

		CP_Settings_Fill(black);
		CP_Font_DrawText("i", 47, 858);

		
		CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_LEFT, CP_TEXT_ALIGN_V_BASELINE);
		CP_Settings_Fill(white);
		CP_Font_DrawText("<-- Hover over for information", 100, 858);

		//Draw save menue
		CP_Settings_Fill(CP_Color_Create(200, 200, 200, 255));
		CP_Graphics_DrawRect(800, 450, 700, 400);
		CP_Settings_NoFill();

		CP_Settings_Fill(CP_Color_Create(200, 200, 200, 255));
		CP_Image_Draw(savebutton, 600, 500, 200, 100,255);
		CP_Settings_NoFill();

		CP_Settings_Fill(CP_Color_Create(200, 200, 200, 255));
		CP_Image_Draw(savebutton, 1000, 500, 200, 100,255);
		CP_Settings_NoFill();

		CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER, CP_TEXT_ALIGN_V_BASELINE);
		CP_Settings_TextSize(55.0f);

		CP_Settings_Fill(black);
		CP_Font_DrawText("want to save before quitting?", 800, 400);
		CP_Settings_NoFill();

		CP_Settings_TextSize(40.0f);
		CP_Settings_Fill(black);
		CP_Font_DrawText("Yes", 600, 500);
		CP_Settings_NoFill();

		CP_Settings_Fill(black);
		CP_Font_DrawText("No", 1000, 500);
		CP_Settings_NoFill();

		if (IsAreaClicked(600, 500, 200, 100, (float)CP_Input_GetMouseX(), (float)CP_Input_GetMouseY()) == 1) {
			CP_Settings_Fill(CP_Color_Create(200, 200, 200, 255));
			CP_Image_Draw(savehover, 600, 500, 200, 100, 255);
			CP_Settings_NoFill();

			CP_Settings_Fill(black);
			CP_Font_DrawText("Yes", 600, 500);
			CP_Settings_NoFill();
		}
		if (IsAreaClicked(1000, 500, 200, 100, (float)CP_Input_GetMouseX(), (float)CP_Input_GetMouseY()) == 1) {
			CP_Settings_Fill(CP_Color_Create(200, 200, 200, 255));
			CP_Image_Draw(savehover, 1000, 500, 200, 100, 255);
			CP_Settings_NoFill();

			CP_Settings_Fill(black);
			CP_Font_DrawText("No", 1000, 500);
			CP_Settings_NoFill();
		}

		if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT)) {
			if (IsAreaClicked(600, 500, 200, 100, (float)CP_Input_GetMouseX(), (float)CP_Input_GetMouseY()) == 1) {
				FILE* mapfile = fopen(mapfilename, "w");
				fwrite(map, sizeof(int), MAX_MAP_SIZE, mapfile);
				fclose(mapfile);
				levelstate = none;
				CP_Engine_SetNextGameState(Level_Menu_Init, Level_Menu_Update, Level_Menu_Exit);
			}

			if (IsAreaClicked(1000, 500, 200, 100, (float)CP_Input_GetMouseX(), (float)CP_Input_GetMouseY()) == 1) {
				levelstate = none;
				CP_Engine_SetNextGameState(Level_Menu_Init, Level_Menu_Update, Level_Menu_Exit);
			}
		}
	}

	//S to save the map
	if (CP_Input_KeyDown(KEY_S) && amountlimit[1] % 2 == 0) {
		FILE* mapfile = fopen(mapfilename, "w");
		fwrite(map,sizeof(int), MAX_MAP_SIZE,mapfile);
		fclose(mapfile);
	}
	if (CP_Input_KeyDown(KEY_Q) && amountlimit[1] % 2 == 0) {
		save = 1;
	}

	// Q to quit and save the map
	

		/*
		if (save==0) {
			FILE* mapfile = fopen(mapfilename, "w");
			fwrite(map, sizeof(int), MAX_MAP_SIZE, mapfile);
			fclose(mapfile);
			levelstate = none;
			CP_Engine_SetNextGameState(Level_Menu_Init, Level_Menu_Update, Level_Menu_Exit);
		} 

		if (save == 1) {
			save = 1;
		}
		*/
	
	
}

void Level_editor_Exit(void) {

	amountlimit[0] = 0;
	amountlimit[1] = 0;
	amountlimit[2] = 0;
	amountlimit[3] = 0;
	amountlimit[4] = 0;
	
}