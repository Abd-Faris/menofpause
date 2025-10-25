#include "cprocessing.h"

CP_Vector;


void enemyvert(CP_Vector *enemy, float size, int map[], int mapX, int *dir) {

	CP_Color red = CP_Color_Create(255, 0, 0, 255);

	CP_Settings_Fill(red);
	CP_Settings_RectMode(CP_POSITION_CENTER);
	CP_Graphics_DrawRect(enemy->x, enemy->y, size, size);


	int speed = 300;
	int mx, my, mp, mx_oP, my_oP, mx_oN, my_oN, offset;// this stuff checks if there is a tile that is white or black and resets it to starting position
	mx = enemy->x / 100;
	my = enemy->y / 100;
	offset = 40;// offset is slightly more than half the palyer length
	mx_oP = (enemy->x + offset) / 100;
	my_oP = (enemy->y + offset) / 100;
	mx_oN = (enemy->x - offset) / 100;
	my_oN = (enemy->y - offset) / 100;
	switch (*dir) {
	case 0: 
		if (map[my_oP * mapX + mx] == 0) {
			enemy->y += speed * CP_System_GetDt();

		}
		else *dir = 1;
			break;
	case 1:
		if (map[my_oN * mapX + mx] == 0) {
			enemy->y -= speed * CP_System_GetDt();
		}
		else *dir = 0;
		break;
	}
}