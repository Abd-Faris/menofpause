#include "cprocessing.h"
#include "utils.h"
#include "control.h"
#include "enemy.h"
#include "Levels.h"
#include "Levels_Var.h"
#include <stdio.h>
#include <stdlib.h>



CP_Vector wallbutton ,userbutton,gatebutton,keybutton,enemybutton,checkpointbutton, portalbutton,endbutton;
CP_Image bg;

int numberstate;
int tempcount[5];
int mapSe;
int buttonsize;
int angle;
int portalid;
int tempid;
int tempportalinfo[200];


void eButton(int type,CP_Color buttonC, CP_Color textC, CP_Color outline, CP_Vector position, int size, char const* text) {
	CP_Settings_StrokeWeight(4.0);
	if (numberstate == type) {
		CP_Settings_Stroke(textC);
	}
	else {
		CP_Settings_Stroke(outline);
	}
	
	CP_Settings_Fill(buttonC);
	CP_Graphics_DrawRect(position.x, position.y, size, size); //easy button
	CP_Settings_NoFill();

	CP_Settings_Fill(textC);
	CP_Font_DrawText(text, position.x, position.y - 30);
	CP_Settings_NoFill();

}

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
		*num = checkpoint;
	}
	if (CP_Input_KeyTriggered(KEY_7)) {
		*num = portal;
	}
	if (CP_Input_KeyTriggered(KEY_8)) {
		*num = end;
	}

	// limit to stop numbers objects being placed when out of editor area
	if ((y** mapX + x)<0){
	
	}
	else {

		if (CP_Input_MouseTriggered(MOUSE_BUTTON_RIGHT) || CP_Input_MouseDragged(MOUSE_BUTTON_RIGHT)) {
			if (map[(y * *mapX + x)] == end) {
				tempcount[4] = 0;
			}
			if (map[(y * *mapX + x)] == user) {
				tempcount[0] = 0;
			}
			if (map[(y * *mapX + x)]/100 == portal) {
				tempid = portalid;
				--tempportalinfo[(map[(y * *mapX + x)]) % 100];
				portalid = map[(y * *mapX + x)] % 100;
			}
			map[(y * *mapX + x)] = ground;
			
		}

		if (*num == wall) {
			if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT) || CP_Input_MouseDragged(MOUSE_BUTTON_LEFT)) {
				if (map[(y * *mapX + x)] == end) {
					tempcount[4] = 0;
				}
				if (map[(y * *mapX + x)] == user) {
					tempcount[0] = 0;
				}
				if (map[(y * *mapX + x)] / 100 == portal) {
					tempid = portalid;
					--tempportalinfo[(map[(y * *mapX + x)]) % 100];
					portalid = map[(y * *mapX + x)] % 100;
				}
				map[(y * *mapX + x)] = wall;
			}
		}
		if (*num == user) {
			if ((tempcount[0] == 0) && (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT) || CP_Input_MouseDragged(MOUSE_BUTTON_LEFT))) {
				if (map[(y * *mapX + x)] == 6) {
					tempcount[4] = 0;
				}
				if ((map[(y * *mapX + x)] / 100) == portal) {
					--tempcount[1];
				}
				if (map[(y * *mapX + x)] / 100 == portal) {
					tempid = portalid;
					--tempportalinfo[(map[(y * *mapX + x)]) % 100];
					portalid = map[(y * *mapX + x)] % 100;
				}
				tempcount[0] += 1;
				map[(y * *mapX + x)] = user;
			}
		}
		if (*num == gate) {
			if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT) || CP_Input_MouseDragged(MOUSE_BUTTON_LEFT)) {
				if (map[(y * *mapX + x)] == end) {
					tempcount[4] = 0;
				}
				if (map[(y * *mapX + x)] == user) {
					tempcount[0] = 0;
				}
				if (map[(y * *mapX + x)] / 100 == portal) {
					tempid = portalid;
					--tempportalinfo[(map[(y * *mapX + x)]) % 100];
					portalid = map[(y * *mapX + x)] % 100;
				}
				map[(y * *mapX + x)] = gate;
			}
		}
		if (*num == key) {
			if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT) || CP_Input_MouseDragged(MOUSE_BUTTON_LEFT)) {
				if (map[(y * *mapX + x)] == end) {
					tempcount[4] = 0;
				}
				if (map[(y * *mapX + x)] == user) {
					tempcount[0] = 0;
				}
				if (map[(y * *mapX + x)] / 100 == portal) {
					tempid = portalid;
					--tempportalinfo[(map[(y * *mapX + x)]) % 100];
					portalid = map[(y * *mapX + x)] % 100;
				}
				map[(y * *mapX + x)] = key;
			}
		}
		if (*num == enemy) {
			if ((CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT) || CP_Input_MouseDragged(MOUSE_BUTTON_LEFT))) {
				if (map[(y * *mapX + x)] == end) {
					tempcount[4] = 0;
				}
				if (map[(y * *mapX + x)] == user) {
					tempcount[0] = 0;
				}
				if (map[(y * *mapX + x)] / 100 == portal) {
					tempid = portalid;
					--tempportalinfo[(map[(y * *mapX + x)]) % 100];
					portalid = map[(y * *mapX + x)] % 100;
				}
				if (angle == 0) {
					map[(y * *mapX + x)] = (enemy * 100) + (3 * 10) + (1 * 1);
				}
				if (angle == 45) {
					map[(y * *mapX + x)] = (enemy * 100) + (0 * 10) + (1 * 1);
				}
				if (angle == 90) {
					map[(y * *mapX + x)] = (enemy * 100) + (0 * 10) + (3 * 1);
				}
				if (angle == 135) {
					map[(y * *mapX + x)] = (enemy * 100) + (0 * 10) + (0 * 1);
				}
				if (angle == 180) {
					map[(y * *mapX + x)] = (enemy * 100) + (3 * 10) + (0 * 1);
				}
				if (angle == 225) {
					map[(y * *mapX + x)] = (enemy * 100) + (1 * 10) + (0 * 1);
				}
				if (angle == 270) {
					map[(y * *mapX + x)] = (enemy * 100) + (1 * 10) + (3 * 1);
				}
				if (angle == 315) {
					map[(y * *mapX + x)] = (enemy * 100) + (1 * 10) + (1 * 1);
				}
			}
		}
		if (*num == checkpoint) {
			if ((CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT) || CP_Input_MouseDragged(MOUSE_BUTTON_LEFT))) {
				if (map[(y * *mapX + x)] == end) {
					tempcount[4] = 0;
				}
				if (map[(y * *mapX + x)] == user) {
					tempcount[0] = 0;
				}
				if (map[(y * *mapX + x)] / 100 == portal) {
					tempid = portalid;
					--tempportalinfo[(map[(y * *mapX + x)]) % 100];
					portalid = map[(y * *mapX + x)] % 100;
				}
				map[(y * *mapX + x)] = checkpoint;
			}
		}
		if (*num == portal) {
			if ((CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT) || CP_Input_MouseDragged(MOUSE_BUTTON_LEFT))) {
				if (map[(y * *mapX + x)] == end) {
					tempcount[4] = 0;
				}
				if (map[(y * *mapX + x)] == user) {
					tempcount[0] = 0;
				}
				if (map[(y * *mapX + x)] / 100 == portal) {
					tempportalinfo[portalid] = tempportalinfo[portalid];
				}
				else {
					map[(y * *mapX + x)] = (portal * 100) + (portalid);
					++tempportalinfo[portalid];
				}
		
				if (tempportalinfo[portalid] == 2) {
					++portalid;
					++tempcount[1];
					tempid = portalid;
				}
			}
		}
		if (*num == end) {
			if ((tempcount[4] == 0) && (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT) || CP_Input_MouseDragged(MOUSE_BUTTON_LEFT))) {
				if (map[(y * *mapX + x)] == user) {
					tempcount[0] = 0;
				}
				if ((map[(y * *mapX + x)] / 100) == portal) {
					--tempcount[1];
				}
				if (map[(y * *mapX + x)] / 100 == portal) {
					tempid = portalid;
					--tempportalinfo[(map[(y * *mapX + x)]) % 100];
					portalid = map[(y * *mapX + x)] % 100;
				}
				tempcount[4] += 1;
				map[(y * *mapX + x)] = end;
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
	CP_Color offgreen = CP_Color_Create(0, 200, 100, 255);
	CP_Color turquoise = CP_Color_Create(48, 213, 200, 255);
	CP_Color green = CP_Color_Create(0, 255, 0, 255);
	CP_Color black = CP_Color_Create(0, 0, 0, 255);


	for (y = 0; y < *mapY; y++) {// check for row
		for (x = 0; x < *mapX; x++) {//check for collum
			temp = (map[(y * *mapX + x)] > 10)? ((map[(y * *mapX + x)])/100): map[(y * *mapX + x)];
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

				int smallangle;
				int Mx= ((map[(y * *mapX + x)]) % 100) / 10;
				int My= ((map[(y * *mapX + x)]) % 100) % 10;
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
				float trix = xo + *mapS / 2;
				float triy = yo + *mapS / 2;
				CP_Settings_Stroke(black);
				CP_Settings_Fill(black);
				CP_Graphics_DrawTriangleAdvanced(trix, triy - ((*mapS / 10)*4), trix - (*mapS / 4), triy + ((*mapS /10) * 2), trix + (*mapS / 4), triy + ((*mapS / 10) * 2), smallangle);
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
				CP_Settings_Fill(turquoise);  //end
				xo = (x * *mapS);
				yo = (y * *mapS);
				int id = ((map[(y * *mapX + x)]) % 100);
				int idtext[16] = { 0 };
				CP_Settings_RectMode(CP_POSITION_CENTER);
				CP_Settings_Stroke(black);
				CP_Graphics_DrawRect(xo + *mapS / 2, yo + *mapS / 2, *mapS, *mapS);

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
	bg = CP_Image_Load("Assets/graphics/walltexture.png");
	int x = 0, y = 0;
	mapX = 1600/mapS;
	mapY = 900/mapS; 
	mapSe = (mapS*0.9);
	buttonsize = 100;
	angle = 0;
	numberstate = wall;
	float buttonscale = 0.08;
	float buttongap = 0.12;
	for (y = 0; y < mapY; y++) {// check for row
		for (x = 0; x < mapX; x++) {//check for collum
			map[(y * mapX + x)]=wall;
		}
	}
	CP_Font_Set(CP_Font_Load("Assets/BoldPixels.ttf"));
	CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER, CP_TEXT_ALIGN_V_BASELINE);

	
	wallbutton = CP_Vector_Set(CP_System_GetWindowWidth() * 0.95, CP_System_GetWindowHeight() * buttonscale); // vector of button 1
	userbutton = CP_Vector_Set(CP_System_GetWindowWidth() * 0.95, CP_System_GetWindowHeight() * (buttonscale+ buttongap)); // vector of button 2
	gatebutton = CP_Vector_Set(CP_System_GetWindowWidth() * 0.95, CP_System_GetWindowHeight() * (buttonscale + (buttongap *2))); // vector of button 2
	keybutton = CP_Vector_Set(CP_System_GetWindowWidth() * 0.95, CP_System_GetWindowHeight() * (buttonscale + (buttongap * 3))); // vector of button 2
	enemybutton = CP_Vector_Set(CP_System_GetWindowWidth() * 0.95, CP_System_GetWindowHeight() * (buttonscale + (buttongap * 4))); // vector of button 2
	checkpointbutton = CP_Vector_Set(CP_System_GetWindowWidth() * 0.95, CP_System_GetWindowHeight() * (buttonscale + (buttongap * 5)));
	portalbutton = CP_Vector_Set(CP_System_GetWindowWidth() * 0.95, CP_System_GetWindowHeight() * (buttonscale + (buttongap * 6)));
	endbutton = CP_Vector_Set(CP_System_GetWindowWidth() * 0.95, CP_System_GetWindowHeight() * (buttonscale + (buttongap * 7))); // vector of button 2

}

void Level_editor_Update(void) {
	CP_Image_Draw(bg, 800, 450, CP_Image_GetWidth(bg), CP_Image_GetHeight(bg), 255);

	if (CP_Input_KeyDown(KEY_R)) {
		FILE* mapfile = fopen("Maps/maptest.txt", "r");
		fread(map, sizeof(int), MAX_MAP_SIZE, mapfile);
		fclose(mapfile);
	}

	CP_Color white = CP_Color_Create(255, 255, 255, 255);
	CP_Color outline = CP_Color_Create(200,200, 200, 255);
	CP_Color blue = CP_Color_Create(0, 100, 255, 255);
	CP_Color yellow = CP_Color_Create(255, 255, 0, 255);
	CP_Color gold = CP_Color_Create(255, 215, 0, 255);
	CP_Color red = CP_Color_Create(255, 50, 0, 255);
	CP_Color green = CP_Color_Create(0, 255, 0, 255);
	CP_Color offgreen = CP_Color_Create(0, 200, 100, 255);
	CP_Color turquoise = CP_Color_Create(48, 213, 200, 255);
	CP_Color black = CP_Color_Create(0, 0, 0, 255);

	CP_Image_Draw(bg, 0.f, 0.f, CP_Image_GetWidth(bg), CP_Image_GetHeight(bg), 255);
	mapedit(map,&mapX, &mapY, &mapSe, &numberstate);
	CP_Settings_StrokeWeight(1.0);
	drawmapstroke(map, &mapX, &mapY, &mapSe);
	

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
	CP_Settings_TextSize(20.0f);
	eButton(wall,white, black, outline, wallbutton, buttonsize, "wall");
	eButton(user,blue, black, outline, userbutton, buttonsize, "player");
	eButton(gate,gold, black, outline, gatebutton, buttonsize, "gate");
	eButton(key,yellow, black, outline, keybutton, buttonsize, "key");
	eButton(enemy,red, black, outline, enemybutton, buttonsize, "enemy");
	eButton(checkpoint, offgreen, black, outline, checkpointbutton, buttonsize, "checkpoint");
	eButton(portal, turquoise, black, outline, portalbutton, buttonsize, "portal");
	eButton(end, green, black, outline, endbutton, buttonsize, "end");

	CP_Settings_NoStroke();
	CP_Settings_Fill(black);
	CP_Graphics_DrawTriangleAdvanced(enemybutton.x, (enemybutton.y + 10) - 30, enemybutton.x - 20, (enemybutton.y + 10) + 15, enemybutton.x + 20, (enemybutton.y + 10) + 15, angle);
	
	

	

	if (CP_Input_KeyDown(KEY_S)) {
		FILE* mapfile = fopen("Maps/maptest.txt", "w");
		fwrite(map,sizeof(int), MAX_MAP_SIZE,mapfile);
		fclose(mapfile);
	}
	if (CP_Input_KeyDown(KEY_Q)) {
			FILE* mapfile = fopen("Maps/maptest.txt", "w");
			fwrite(map, sizeof(int), MAX_MAP_SIZE, mapfile);
			fclose(mapfile);
			CP_Engine_SetNextGameState(Level_Menu_Init, Level_Menu_Update, Level_Menu_Exit);;
	}
	
}

void Level_editor_Exit(void) {
	int portalpair = tempcount[1] / 2;
	for (int i = 0; i < tempcount[1]; ++i) {
		tempportalinfo[i] = 0;
	}
	portalid = 0;

	tempcount[0] = 0;
	tempcount[1] = 0;
	tempcount[2] = 0;
	tempcount[3] = 0;
	tempcount[4] = 0;
	
}