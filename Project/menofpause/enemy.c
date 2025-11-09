#include "cprocessing.h"
#include "control.h"
#include "levels.h"
#include <math.h>
#include <stdio.h>

CP_Image enemyup, enemydown, enemyright, enemyleft;

struct enemy {
	int x;
	int y;
	int movementX;
	int movementY;
};

void enemytest(struct enemy* pos, int mapS, int map[], int mapX) {
	float tileS = mapS;
	float playerS = 70.0f * (tileS / 100.0f);

	enemyup = CP_Image_Load("Assets/graphics/enemy up.png");
	enemydown = CP_Image_Load("Assets/graphics/enemy down.png");
	enemyright = CP_Image_Load("Assets/graphics/enemy right.png");
	enemyleft = CP_Image_Load("Assets/graphics/enemy left.png");
	CP_Settings_ImageMode(CP_POSITION_CENTER);

	float dt = CP_System_GetDt(); // finds deltatime

	//determines game difficulty
	int speed_scalar = 1;
	int diff = game_difficulty();
	if (diff > 0) { //increases enemy speed if diff is not easy
		speed_scalar *= 1.5;
	}
	int speed = (300 * (tileS / 100.0f)) * speed_scalar;
	int L_x, R_x, T_y, B_y;
	int dx = 0, dy = 0;

	if (pos->movementX == 0) {
		CP_Image_Draw(enemyright, pos->x, pos->y, playerS, playerS, 255); // Right
		dx += speed * dt;
	}

	if (pos->movementX == 1) {
		CP_Image_Draw(enemyleft, pos->x, pos->y, playerS, playerS, 255); //left
		dx -= speed * dt;
	}

	if (pos->movementY == 0) {
		CP_Image_Draw(enemydown, pos->x, pos->y, playerS, playerS, 255); // Down
		dy += speed * dt; 
	}

	if (pos->movementY == 1) {
		CP_Image_Draw(enemyup, pos->x, pos->y, playerS, playerS, 255); // Up
		dy -= speed * dt;
	}

	pos->x += dx;

	L_x = (int)(pos->x - (playerS / 2.0)) / tileS;
	R_x = (int)(pos->x + (playerS / 2.0)) / tileS;
	T_y = (int)(pos->y - (playerS / 2.0)) / tileS;
	B_y = (int)(pos->y + (playerS / 2.0)) / tileS;

	int TR = map[T_y * mapX + R_x];
	int TL = map[T_y * mapX + L_x];
	int BR = map[B_y * mapX + R_x];
	int BL = map[B_y * mapX + L_x];


	//D MOVEMENT RIGHT
	//if wall is present on the right of TR || BR corners
	if (dx > 0 && (TR == 1 || BR == 1)) {
		//push player back to playable area
		//(tileLength * x tiles) - half player size - 0.1f
		pos->x = (R_x * tileS) - (playerS / 2.0) - 0.001f;
		//reset dx
		dx = 0;
		pos->movementX = 1;
	}
	//A MOVEMENT LEFT
	//if wall is present on the left of TL || BL corners
	if (dx < 0 && ((map[T_y * mapX + L_x] == 1) || (map[B_y * mapX + L_x] == 1))) {
		//push player back to playable area
		pos->x = ((L_x + 1) * tileS) + (playerS / 2.0) + 0.001f;
		//resets dx
		dx = 0;
		pos->movementX = 0;
	}

	pos->y += dy;

	
	L_x = (int)(pos->x - (playerS / 2.0)) / tileS;
	R_x = (int)(pos->x + (playerS / 2.0)) / tileS;
	T_y = (int)(pos->y - (playerS / 2.0)) / tileS;
	B_y = (int)(pos->y + (playerS / 2.0)) / tileS;

	
	//resolve y axis collision using AABB
	//S MOVEMENT DOWN
	//if wall is present in front of BL || BR corners
	if (dy > 0 && ((map[B_y * mapX + L_x] == 1) || (map[B_y * mapX + R_x] == 1))) {
		//push player back to playable area
		pos->y = (B_y * tileS) - (playerS / 2.0) - 0.001f;
		dy = 0;

		pos->movementY = 1;
		//player1->y -= speed * CP_System_GetDt();
	}
	//W MOVEMENT UP
	//if wall is present in front of TL || TR corners
	if (dy < 0 && ((map[T_y * mapX + L_x] == 1) || (map[T_y * mapX + R_x] == 1))) {
		//push player back to playable area
		pos->y = (B_y * tileS) + (playerS / 2.0) + 0.001f;
		dy = 0;
		pos->movementY = 0;
		//player1->y += speed * CP_System_GetDt();
	}
	

}

//NOT IN USE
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
		if (map[my_oP * mapX + mx] != 1) {
			enemy->y += speed * CP_System_GetDt();

		}
		else *dir = 1;
			break;
	case 1:
		if (map[my_oN * mapX + mx] != 1) {
			enemy->y -= speed * CP_System_GetDt();
		}
		else *dir = 0;
		break;
	}
}

int collisionenemy(CP_Vector * player,int size, struct enemy* pos) {
	
	float scalar = size / 100.0f;
	float halfA = (scalar * 0.7) / 2.0;
	float halfB = (scalar * 0.7) / 2.0;

	// Check overlap along x and y axes
	if (fabs(player->x - pos->x) <= (halfA + halfB) &&
		fabs(player->y - pos->y) <= (halfA + halfB)) {
		return 1; // Collision detected
	}
	else {
		return 0; // No collision
	}

}
