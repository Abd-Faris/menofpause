#include "cprocessing.h"
#include "control.h"
#include <math.h>
#include <stdio.h>

CP_Vector;


void enemyvert(CP_Vector *enemy, int size, int map[], int mapX, int *dir) {

	CP_Color red = CP_Color_Create(255, 0, 0, 255);


	float tileS = size;
	float playerS = 70.0f * (tileS / 100.0f);

	CP_Settings_Fill(red);
	CP_Settings_RectMode(CP_POSITION_CENTER);
	CP_Graphics_DrawRect(enemy->x, enemy->y, size, size);

	float dt = CP_System_GetDt(); // finds deltatime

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

int collisionenemy(CP_Vector * player, float size, CP_Vector * enemy) {
	
	/*float leftplay = player->x - 70 / 2;
	float rightplay = player->x + 70 / 2;
	float topplay = player->y - 70 / 2;
	float bottomplay = player->y + 70 / 2;

	float cpleft = enemy->x - size / 2;
	float cpright = enemy->x + size / 2;
	float cptop = enemy->y - size / 2;
	float cpbottom = enemy->y + size / 2;



	if (leftplay > cpright || rightplay < cpleft || topplay > cpbottom || bottomplay < cptop) {
		return 0;
	}
	else {
		return 1;
	}*/
	float halfA = 70 / 2.0;
	float halfB = 70 / 2.0;

	// Check overlap along x and y axes
	if (fabs(player->x - enemy->x) <= (halfA + halfB) &&
		fabs(player->y - enemy->y) <= (halfA + halfB)) {
		return 1; // Collision detected
	}
	else {
		return 0; // No collision
	}

}

typedef struct enemy {
	float x;
	float y;
	float size;
}enemy;

enemy pos[] = {
	{100,100,70}
};

void enemyhor(enemy pos, float size, int map[], int mapX, int* dir) {

	CP_Color red = CP_Color_Create(255, 0, 0, 255);

	CP_Settings_Fill(red);
	CP_Settings_RectMode(CP_POSITION_CENTER);
	CP_Graphics_DrawRect(pos.x, pos.y, size, size);


	int speed = 300;
	int mx, my, mp, mx_oP, my_oP, mx_oN, my_oN, offset;// this stuff checks if there is a tile that is white or black and resets it to starting position
	mx = pos.x / 100;
	my = pos.y / 100;
	offset = 40;// offset is slightly more than half the palyer length
	mx_oP = (pos.x + offset) / 100;
	my_oP = (pos.y + offset) / 100;
	mx_oN = (pos.x - offset) / 100;
	my_oN = (pos.y - offset) / 100;



	switch (*dir) {
	case 0:
		if (map[mx_oP * mapX + my] == 0) {
			pos.x += speed * CP_System_GetDt();

		}
		else *dir = 1;
		break;
	case 1:
		if (map[mx_oN * mapX + my] == 0) {
			pos.x -= speed * CP_System_GetDt();
		}
		else *dir = 0;
		break;
	}
}