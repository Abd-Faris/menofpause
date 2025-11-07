#include "cprocessing.h"
#include "utils.h"
#include "control.h"
#include "enemy.h"
#include "Levels.h"
#include "Levels_Var.h"
#include <stdio.h>
#include <stdlib.h>



CP_Image bg;
CP_Vector wallbutton ,userbutton,gatebutton,keybutton,enemybutton,endbutton;

int numberstate;
//int mapX = 32, mapY = 18, mapS = 50;
//int map[576] = { 0 };
int tempcount[5] = { 0,0,0,0,0 };
int mapX = 16, mapY = 9, mapS = 100;
int mapSe = 90;
int buttonsize = 130;
int map[144] = { 0 };
int angle = 0;



void mapedit(int map[], int *mapX, int *mapY, int *mapS,int *num) {
	// checks the mouse location and assign x and y for finding index, only use in available area
	int x = 0, y = 0;
	if ((CP_Input_GetMouseX() >= 0 && CP_Input_GetMouseX() <= (*mapS * *mapX)) && (CP_Input_GetMouseY() >= 0 && CP_Input_GetMouseY() <= (*mapS * *mapY))) {
		x = (int)CP_Input_GetMouseX() / *mapS;
		y = (int)CP_Input_GetMouseY() / *mapS;
	}
	else {
		x = -1000;
		y = -1000;
	}
	//changes which object to put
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
		*num = end;
	}

	// limit to stop numbers objects being placed when out of editor area
	if ((y** mapX + x)<0){
	
	}
	else {

		if (CP_Input_MouseTriggered(MOUSE_BUTTON_RIGHT) || CP_Input_MouseDragged(MOUSE_BUTTON_RIGHT)) {
			if (map[y * *mapX + x] == end) {
				tempcount[4] = 0;
			}
			if (map[y * *mapX + x] == user) {
				tempcount[0] = 0;
			}
			map[y * *mapX + x] = ground;
		}

		if (*num == wall) {
			if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT) || CP_Input_MouseDragged(MOUSE_BUTTON_LEFT)) {
				if (map[y * *mapX + x] == end) {
					tempcount[4] = 0;
				}
				if (map[y * *mapX + x] == user) {
					tempcount[0] = 0;
				}
				map[y * *mapX + x] = 1;
			}
		}
		if (*num == user) {
			if ((tempcount[0] == 0) && (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT) || CP_Input_MouseDragged(MOUSE_BUTTON_LEFT))) {
				if (map[y * *mapX + x] == 6) {
					tempcount[4] = 0;
				}
				tempcount[0] += 1;
				map[y * *mapX + x] = user;
			}
		}
		if (*num == gate) {
			if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT) || CP_Input_MouseDragged(MOUSE_BUTTON_LEFT)) {
				if (map[y * *mapX + x] == end) {
					tempcount[4] = 0;
				}
				if (map[y * *mapX + x] == user) {
					tempcount[0] = 0;
				}
				map[y * *mapX + x] = gate;
			}
		}
		if (*num == key) {
			if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT) || CP_Input_MouseDragged(MOUSE_BUTTON_LEFT)) {
				if (map[y * *mapX + x] == end) {
					tempcount[4] = 0;
				}
				if (map[y * *mapX + x] == user) {
					tempcount[0] = 0;
				}
				map[y * *mapX + x] = key;
			}
		}
		if (*num == enemy) {
			if ((CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT) || CP_Input_MouseDragged(MOUSE_BUTTON_LEFT))) {
				if (map[y * *mapX + x] == end) {
					tempcount[4] = 0;
				}
				if (map[y * *mapX + x] == user) {
					tempcount[0] = 0;
				}
				if (angle == 0) {
					map[y * *mapX + x] = (enemy * 100) + (3 * 10) + (1 * 1);
				}
				if (angle == 45) {
					map[y * *mapX + x] = (enemy * 100) + (0 * 10) + (1 * 1);
				}
				if (angle == 90) {
					map[y * *mapX + x] = (enemy * 100) + (0 * 10) + (3 * 1);
				}
				if (angle == 135) {
					map[y * *mapX + x] = (enemy * 100) + (0 * 10) + (0 * 1);
				}
				if (angle == 180) {
					map[y * *mapX + x] = (enemy * 100) + (3 * 10) + (0 * 1);
				}
				if (angle == 225) {
					map[y * *mapX + x] = (enemy * 100) + (1 * 10) + (0 * 1);
				}
				if (angle == 270) {
					map[y * *mapX + x] = (enemy * 100) + (1 * 10) + (3 * 1);
				}
				if (angle == 315) {
					map[y * *mapX + x] = (enemy * 100) + (1 * 10) + (1 * 1);
				}
			}
		}
		if (*num == end) {
			if ((tempcount[4] == 0) && (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT) || CP_Input_MouseDragged(MOUSE_BUTTON_LEFT))) {
				if (map[y * *mapX + x] == user) {
					tempcount[0] = 0;
				}
				tempcount[4] += 1;
				map[y * *mapX + x] = end;
			}
		}
	}

}

void drawmapstroke(int map[], int* mapX, int* mapY, int* mapS) {
	int x, y, xo, yo;
	int temp;
	CP_Color white = CP_Color_Create(255, 255, 255, 255);
	CP_Color grey = CP_Color_Create(125, 125, 125, 255);
	CP_Color blue = CP_Color_Create(0, 100, 255, 255);
	CP_Color yellow = CP_Color_Create(255, 255, 0, 255);
	CP_Color gold = CP_Color_Create(255, 215, 0, 255);
	CP_Color red = CP_Color_Create(255, 50, 0, 255);
	CP_Color green = CP_Color_Create(0, 255, 0, 255);
	CP_Color black = CP_Color_Create(0, 0, 0, 255);


	for (y = 0; y < *mapY; y++) {// check for row
		for (x = 0; x < *mapX; x++) {//check for collum
			temp = (map[y * *mapX + x] > 10)? ((map[y * *mapX + x])/100): map[y * *mapX + x];
			switch (temp) {	
			case ground:
				CP_Settings_Fill(grey);   //ground
				xo = (x * *mapS);
				yo = (y * *mapS);
				CP_Settings_RectMode(CP_POSITION_CENTER);
				CP_Settings_Stroke(black);
				CP_Graphics_DrawRect(xo + *mapS / 2, yo + *mapS / 2, *mapS, *mapS);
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

				CP_Settings_TextSize(30.f);
				CP_Settings_Fill(black);
				CP_Font_DrawText("player", xo + *mapS / 2, yo + *mapS / 2);
				break;
			case gate:
				CP_Settings_Fill(gold);   //gate
				xo = (x * *mapS);
				yo = (y * *mapS);
				CP_Settings_RectMode(CP_POSITION_CENTER);
				CP_Settings_Stroke(black);
				CP_Graphics_DrawRect(xo + *mapS / 2, yo + *mapS / 2, *mapS, *mapS);

				CP_Settings_TextSize(30.f);
				CP_Settings_Fill(black);
				CP_Font_DrawText("gate", xo + *mapS / 2, yo + *mapS / 2);
				break;
			case key:
				CP_Settings_Fill(yellow); //key
				xo = (x * *mapS);
				yo = (y * *mapS);
				CP_Settings_RectMode(CP_POSITION_CENTER);
				CP_Settings_Stroke(black);
				CP_Graphics_DrawRect(xo + *mapS / 2, yo + *mapS / 2, *mapS, *mapS);

				CP_Settings_TextSize(30.f);
				CP_Settings_Fill(black);
				CP_Font_DrawText("key", xo + *mapS / 2, yo + *mapS / 2);
				break;
			case enemy:
				CP_Settings_Fill(red);    //enemy
				xo = (x * *mapS);
				yo = (y * *mapS);
				CP_Settings_RectMode(CP_POSITION_CENTER);
				CP_Settings_Stroke(black);
				CP_Graphics_DrawRect(xo + *mapS / 2, yo + *mapS / 2, *mapS, *mapS);

				CP_Settings_TextSize(30.f);
				CP_Settings_Fill(black);
				CP_Font_DrawText("enemy", xo + *mapS / 2, (yo + *mapS / 2)-15);
				int smallangle;
				int Mx= ((map[y * *mapX + x]) % 100)/10;
				int My= ((map[y * *mapX + x]) % 100) % 10;
				if (Mx==3 && My==1) {
					smallangle =0;
				}
				if (Mx == 0 && My == 1) {
					smallangle = 45;
				}
				if (Mx == 0 && My == 3) {
					smallangle = 90;
				}
				if (Mx == 0 && My == 0) {
					smallangle =135;
				}
				if (Mx == 3 && My == 0) {
					smallangle = 180;
				}
				if (Mx == 1 && My == 0) {
					smallangle = 225;
				}
				if (Mx == 1 && My == 3) {
					smallangle = 270;
				}
				if (Mx == 1 && My == 1) {
					smallangle = 315;
				}
				CP_Settings_Stroke(black);
				CP_Settings_Fill(black);
				CP_Graphics_DrawTriangleAdvanced(xo + *mapS / 2, (((yo + *mapS / 2) + 15) + 15) - 40, xo + *mapS / 2 - 15, (((yo + *mapS / 2) + 15) + 10), xo + *mapS / 2 + 15, (((yo + *mapS / 2) + 15) + 10), smallangle);
				break;
			case end:
				CP_Settings_Fill(green);  //end
				xo = (x * *mapS);
				yo = (y * *mapS);
				CP_Settings_RectMode(CP_POSITION_CENTER);
				CP_Settings_Stroke(black);
				CP_Graphics_DrawRect(xo + *mapS / 2, yo + *mapS / 2, *mapS, *mapS);

				CP_Settings_TextSize(30.f);
				CP_Settings_Fill(black);
				CP_Font_DrawText("end", xo + *mapS / 2, yo + *mapS / 2);
				break;
			default:
				CP_Settings_Fill(grey);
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
	int x = 0, y = 0;
	numberstate = wall;
	for (y = 0; y < mapY; y++) {// check for row
		for (x = 0; x < mapX; x++) {//check for collum
			map[y * mapX + x]=wall;
		}
	}
	CP_Font_Set(CP_Font_Load("Assets/BoldPixels.ttf"));
	CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER, CP_TEXT_ALIGN_V_BASELINE);
	float buttonscale = 0.09;
	wallbutton = CP_Vector_Set(CP_System_GetWindowWidth() * 0.95, CP_System_GetWindowHeight() * buttonscale); // vector of button 1
	userbutton = CP_Vector_Set(CP_System_GetWindowWidth() * 0.95, CP_System_GetWindowHeight() * (buttonscale+0.16)); // vector of button 2
	gatebutton = CP_Vector_Set(CP_System_GetWindowWidth() * 0.95, CP_System_GetWindowHeight() * (buttonscale + (0.16*2))); // vector of button 2
	keybutton = CP_Vector_Set(CP_System_GetWindowWidth() * 0.95, CP_System_GetWindowHeight() * (buttonscale + (0.16 * 3))); // vector of button 2
	enemybutton = CP_Vector_Set(CP_System_GetWindowWidth() * 0.95, CP_System_GetWindowHeight() * (buttonscale + (0.16 * 4))); // vector of button 2
	endbutton = CP_Vector_Set(CP_System_GetWindowWidth() * 0.95, CP_System_GetWindowHeight() * (buttonscale + (0.16 * 5))); // vector of button 2

}

void Level_editor_Update(void) {
	CP_Graphics_ClearBackground(CP_Color_Create(128, 128, 128, 255));
	if (CP_Input_KeyDown(KEY_R)) {
		FILE* mapfile = fopen("Assets/map4.txt", "r");
		fread(map, sizeof(int), MAP_SIZE, mapfile);
		fclose(mapfile);
	}
	CP_Color white = CP_Color_Create(255, 255, 255, 255);
	CP_Color grey = CP_Color_Create(125, 125, 125, 255);
	CP_Color blue = CP_Color_Create(0, 100, 255, 255);
	CP_Color yellow = CP_Color_Create(255, 255, 0, 255);
	CP_Color gold = CP_Color_Create(255, 215, 0, 255);
	CP_Color red = CP_Color_Create(255, 50, 0, 255);
	CP_Color green = CP_Color_Create(0, 255, 0, 255);
	CP_Color black = CP_Color_Create(0, 0, 0, 255);

	CP_Image_Draw(bg, 0.f, 0.f, CP_Image_GetWidth(bg), CP_Image_GetHeight(bg), 255);
	mapedit(map,&mapX, &mapY, &mapSe, &numberstate);
	drawmapstroke(map, &mapX, &mapY, &mapSe);
	CP_Settings_TextSize(45.0f);

	if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT)) {
		if (IsAreaClicked(wallbutton.x, wallbutton.y, buttonsize, buttonsize, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
			numberstate = wall;
		}
		if (IsAreaClicked(userbutton.x, userbutton.y, buttonsize, buttonsize, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
			numberstate = user;
		}
		if (IsAreaClicked(gatebutton.x, gatebutton.y, buttonsize, buttonsize, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
			numberstate = gate;
		}
		if (IsAreaClicked(keybutton.x, keybutton.y, buttonsize, buttonsize, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
			numberstate = key;
		}
		if (IsAreaClicked(enemybutton.x, enemybutton.y, buttonsize, buttonsize, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
			numberstate = enemy;
			angle += 45;
			if (angle >= 360) {
				angle = 0;
			}
		}
		if (IsAreaClicked(endbutton.x, endbutton.y, buttonsize, buttonsize, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
			numberstate = end;
		}
	}
	
	if (numberstate == wall) {
		CP_Settings_Stroke(black);
	}else CP_Settings_NoStroke();

		CP_Settings_Fill(white);
		CP_Graphics_DrawRect(wallbutton.x, wallbutton.y, buttonsize, buttonsize); //easy button
		CP_Settings_NoFill();

		CP_Settings_Fill(black);
		CP_Font_DrawText("wall", wallbutton.x, wallbutton.y - 30);
		CP_Settings_NoFill();
	

	if (numberstate == user) {
		CP_Settings_Stroke(black);
	}else CP_Settings_NoStroke();

	CP_Settings_Fill(blue);
	CP_Graphics_DrawRect(userbutton.x, userbutton.y, buttonsize, buttonsize); //easy button
	CP_Settings_NoFill();

	CP_Settings_Fill(black);
	CP_Font_DrawText("player", userbutton.x, userbutton.y - 30);
	CP_Settings_NoFill();
	

	if (numberstate == gate) {
		CP_Settings_Stroke(black);
	}
	else CP_Settings_NoStroke();


	CP_Settings_Fill(gold);
	CP_Graphics_DrawRect(gatebutton.x, gatebutton.y, buttonsize, buttonsize); //easy button
	CP_Settings_NoFill();

	CP_Settings_Fill(black);
	CP_Font_DrawText("gate", gatebutton.x, gatebutton.y - 30);
	CP_Settings_NoFill();

	if (numberstate == key) {
		CP_Settings_Stroke(black);
	}
	else CP_Settings_NoStroke();

	CP_Settings_Fill(yellow);
	CP_Graphics_DrawRect(keybutton.x, keybutton.y, buttonsize, buttonsize); //easy button
	CP_Settings_NoFill();

	CP_Settings_Fill(black);
	CP_Font_DrawText("key", keybutton.x, keybutton.y - 30);
	CP_Settings_NoFill();

	if (numberstate == enemy) {
		CP_Settings_Stroke(black);
	}
	else CP_Settings_NoStroke();


	CP_Settings_Fill(red);
	CP_Graphics_DrawRect(enemybutton.x, enemybutton.y, buttonsize, buttonsize); //easy button
	CP_Settings_NoFill();

	CP_Settings_Stroke(black);
	CP_Settings_Fill(black);
	CP_Graphics_DrawTriangleAdvanced(enemybutton.x, (enemybutton.y + 10) - 30, enemybutton.x - 20, (enemybutton.y + 10) + 15, enemybutton.x + 20, (enemybutton.y + 10) + 15, angle);

	CP_Settings_Fill(black);
	CP_Font_DrawText("enemy", enemybutton.x, enemybutton.y - 30);
	CP_Settings_NoFill();

	if (numberstate == end) {
		CP_Settings_Stroke(black);
	}
	else CP_Settings_NoStroke();


	CP_Settings_Fill(green);
	CP_Graphics_DrawRect(endbutton.x, endbutton.y, buttonsize, buttonsize); //easy button
	CP_Settings_NoFill();

	CP_Settings_Fill(black);
	CP_Font_DrawText("end", endbutton.x, endbutton.y - 30);
	CP_Settings_NoFill();
	

	
	if (CP_Input_KeyDown(KEY_S)) {
		FILE* mapfile = fopen("Assets/map4.txt", "w");
		fwrite(map,sizeof(int), MAP_SIZE,mapfile);
		fclose(mapfile);
	}
	if (CP_Input_KeyDown(KEY_Q)) {
			FILE* mapfile = fopen("Assets/map4.txt", "w");
			fwrite(map, sizeof(int), MAP_SIZE, mapfile);
			fclose(mapfile);
			CP_Engine_SetNextGameState(Level_Menu_Init, Level_Menu_Update, Level_Menu_Exit);;
	}
}

void Level_editor_Exit(void) {
	tempcount[0] = 0;
	tempcount[1] = 0;
	tempcount[2] = 0;
	tempcount[3] = 0;
	tempcount[4] = 0;
}