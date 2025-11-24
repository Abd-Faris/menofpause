#include "cprocessing.h"
#include "control.h"
#include "levels.h"
#include "Levels_Var.h"
#include <math.h>
#include <stdio.h>

CP_Image enemyup, enemydown, enemyright, enemyleft;
CP_Sound dieSFX = NULL;

struct enemy {
	int x;
	int y;
	int movementX;
	int movementY;
};

void enemytest(struct enemy* pos, int mapS, int map[], int mapX) {
	float tileS = (float)mapS;
	float playerS = 70.0f * (tileS / 100.0f);

	enemyup = CP_Image_Load("Assets/graphics/enemy up.png");
	enemydown = CP_Image_Load("Assets/graphics/enemy down.png");
	enemyright = CP_Image_Load("Assets/graphics/enemy right.png");
	enemyleft = CP_Image_Load("Assets/graphics/enemy left.png");
	CP_Settings_ImageMode(CP_POSITION_CENTER);

	float dt = CP_System_GetDt(); // finds deltatime

	//determines game difficulty
	double speed_scalar = 1;
	int diff = game_difficulty();
	if (diff > 0) { //increases enemy speed if diff is not easy
		speed_scalar *= 2.0f;
	}

	int speed = (int)(300 * (tileS / 100.0f)) * (int)speed_scalar;
	int L_x, R_x, T_y, B_y;
	float dx = 0, dy = 0;

	if (pos->movementX == 0) {
		CP_Image_Draw(enemyright, (float)pos->x, (float)pos->y, playerS, playerS, 255); // Right
		dx += speed * dt;
	}

	if (pos->movementX == 1) {
		CP_Image_Draw(enemyleft, (float)pos->x, (float)pos->y, playerS, playerS, 255); //left
		dx -= speed * dt;
	}

	if (pos->movementY == 0) {
		CP_Image_Draw(enemydown, (float)pos->x, (float)pos->y, playerS, playerS, 255); // Down
		dy += speed * dt; 
	}

	if (pos->movementY == 1) {
		CP_Image_Draw(enemyup, (float)pos->x, (float)pos->y, playerS, playerS, 255); // Up
		dy -= speed * dt;
	}

	pos->x += (int)dx;

	L_x = (int)(pos->x - (playerS / 2.0)) / (int)tileS;
	R_x = (int)(pos->x + (playerS / 2.0)) / (int)tileS;
	T_y = (int)(pos->y - (playerS / 2.0)) / (int)tileS;
	B_y = (int)(pos->y + (playerS / 2.0)) / (int)tileS;

	int TR = map[T_y * mapX + R_x];
	int TL = map[T_y * mapX + L_x];
	int BR = map[B_y * mapX + R_x];
	int BL = map[B_y * mapX + L_x];

	//determine collision booleans for corners
	//1 if hits wall [1] or hits lock [3] without key
	int boolTR = (TR == wall) || (TR == gate);
	int boolTL = (TL == wall) || (TL == gate);
	int boolBR = (BR == wall) || (BR == gate);
	int boolBL = (BL == wall) || (BL == gate);

	//D MOVEMENT RIGHT
	//if wall is present on the right of TR || BR corners
	if (dx > 0 && (boolTR || boolBR)) {
		//push player back to playable area
		//(tileLength * x tiles) - half player size - 0.1f
		pos->x = (int)((R_x * tileS) - (playerS / 2.0f) - 0.001f);
		//reset dx
		dx = 0;
		pos->movementX = 1;
	}
	//A MOVEMENT LEFT
	//if wall is present on the left of TL || BL corners
	if (dx < 0 && (boolTL || boolBL)) {
		//push player back to playable area
		pos->x = (int)(((L_x + 1) * tileS) + (playerS / 2.0f) + 0.001f);
		//resets dx
		dx = 0;
		pos->movementX = 0;
	}

	pos->y += (int)dy;

	
	L_x = (int)(pos->x - (playerS / 2.0)) / (int)tileS;
	R_x = (int)(pos->x + (playerS / 2.0)) / (int)tileS;
	T_y = (int)(pos->y - (playerS / 2.0)) / (int)tileS;
	B_y = (int)(pos->y + (playerS / 2.0)) / (int)tileS;

	TR = map[T_y * mapX + R_x];
	TL = map[T_y * mapX + L_x];
	BR = map[B_y * mapX + R_x];
	BL = map[B_y * mapX + L_x];

	//determine collision booleans for corners
	//1 if hits wall [1] or hits lock [3] without key
	boolTR = (TR == wall) || (TR == gate);
	boolTL = (TL == wall) || (TL == gate);
	boolBR = (BR == wall) || (BR == gate);
	boolBL = (BL == wall) || (BL == gate);
	
	//resolve y axis collision using AABB
	//S MOVEMENT DOWN
	//if wall is present in front of BL || BR corners
	if (dy > 0 && (boolBL || boolBR)) {
		//push player back to playable area
		pos->y = (int)((B_y * tileS) - (playerS / 2.0f) - 0.001f);
		dy = 0;

		pos->movementY = 1;
		//player1->y -= speed * CP_System_GetDt();
	}
	//W MOVEMENT UP
	//if wall is present in front of TL || TR corners
	if (dy < 0 && (boolTL || boolTR)) {
		//push player back to playable area
		pos->y = (int)((B_y * tileS) + (playerS / 2.0f) + 0.001f);
		dy = 0;
		pos->movementY = 0;
		//player1->y += speed * CP_System_GetDt();
	}
	

}

void pauseenemy(struct enemy* pos, int mapS) {
	
	enemyup = CP_Image_Load("Assets/graphics/enemy up.png");
	enemydown = CP_Image_Load("Assets/graphics/enemy down.png");
	enemyright = CP_Image_Load("Assets/graphics/enemy right.png");
	enemyleft = CP_Image_Load("Assets/graphics/enemy left.png");
	CP_Settings_ImageMode(CP_POSITION_CENTER);
	float tileS = (float)mapS;
	float playerS = 70.0f * (tileS / 100.0f);

	if (pos->movementX == 0) {
		CP_Image_Draw(enemyright, (float)pos->x, (float)pos->y, playerS, playerS, 255); // Right
	}

	if (pos->movementX == 1) {
		CP_Image_Draw(enemyleft, (float)pos->x, (float)pos->y, playerS, playerS, 255); //left
	}

	if (pos->movementY == 0) {
		CP_Image_Draw(enemydown, (float)pos->x, (float)pos->y, playerS, playerS, 255); // Down
	}

	if (pos->movementY == 1) {
		CP_Image_Draw(enemyup, (float)pos->x, (float)pos->y, playerS, playerS, 255); // Up
	}

}

int collisionenemy(CP_Vector * player,int size, struct enemy* pos) {
	
	//float scalar = size / 100.0f;
	float halfA = (float)((size * 0.7) / 2.0);
	float halfB = (float)((size * 0.7) / 2.0);

	// Check overlap along x and y axes
	if (fabs(player->x - pos->x) <= (halfA + halfB) &&
		fabs(player->y - pos->y) <= (halfA + halfB)) {
		//play sfx
		dieSFX = CP_Sound_Load("Assets/sfx/die.wav");
		CP_Sound_Play(dieSFX);
		return 1; // Collision detected
	}
	else {
		return 0; // No collision
	}

}
