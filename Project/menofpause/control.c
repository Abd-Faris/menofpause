#include "cprocessing.h"

// use a CP_Vector thx
void player(CP_Vector *player1, int map[], int mapX) {

	CP_Color blue = CP_Color_Create(0, 0, 255, 255);

	CP_Settings_Fill(blue);
	CP_Settings_RectMode(CP_POSITION_CENTER);
	CP_Graphics_DrawRect(player1->x, player1->y, 70.0f, 70.0f);


	float dt = CP_System_GetDt(); // finds deltatime

	int speed = 300;
	int mx, my, mp, mx_oP, my_oP, mx_oN, my_oN, offset;// this stuff checks if there is a tile that is white or black and resets it to starting position
	mx = player1->x / 100;
	my = player1->y / 100;
	offset = 40;// offset is slightly more than half the palyer length
	mx_oP = (player1->x + offset) / 100;
	my_oP = (player1->y + offset) / 100;
	mx_oN = (player1->x - offset) / 100;
	my_oN = (player1->y - offset) / 100;
	int L_x, R_x, T_y, B_y;
	L_x = (player1->x - 35)/100;
	R_x = (player1->x + 35)/100;
	T_y = (player1->y - 35)/100;
	B_y = (player1->y + 35)/100;

	if (CP_Input_KeyTriggered(KEY_D) || CP_Input_KeyDown(KEY_D)) { // moves right when d pressed or held

		if (map[R_x * mapX + mx_oP] == 0) {
					player1->x += speed * CP_System_GetDt();
		}
	}

	if (CP_Input_KeyTriggered(KEY_A) || CP_Input_KeyDown(KEY_A)) { // moves left when a pressed or held
		if (map[my * mapX + mx_oN] == 0) {
			if ((map[my_oN * mapX + mx] == 0) || (map[my_oP * mapX + mx] == 0)) {
				player1->x -= speed * CP_System_GetDt();
			}
		}
	}

	if (CP_Input_KeyTriggered(KEY_S) || CP_Input_KeyDown(KEY_S)) { // moves down when s pressed or held
		if (map[my_oP * mapX + mx] == 0) {
			player1->y += speed * CP_System_GetDt();

		}
	}

	if (CP_Input_KeyTriggered(KEY_W) || CP_Input_KeyDown(KEY_W)) { // moves up when w pressed or held
		if (map[my_oN * mapX + mx] == 0) {
			player1->y -= speed * CP_System_GetDt();
		}
	}
}

//normal movement IF NOT USING CP_Vector
void movePlayer(float *posX, float *posY) {
	float dt = CP_System_GetDt();
	float speed = 300;
	if (CP_Input_KeyDown(KEY_D)) *posX += speed * dt;
	if (CP_Input_KeyDown(KEY_A)) *posX -= speed * dt;
	if (CP_Input_KeyDown(KEY_S)) *posY += speed * dt;
	if (CP_Input_KeyDown(KEY_W)) *posY -= speed * dt;
}

//normal movement IF USING CP_Vector
void movePlayerV(CP_Vector *position) {
	float dt = CP_System_GetDt();
	float speed = 300;
	if (CP_Input_KeyDown(KEY_D)) position->x += speed * dt;
	if (CP_Input_KeyDown(KEY_A)) position->x -= speed * dt;
	if (CP_Input_KeyDown(KEY_S)) position->y += speed * dt;
	if (CP_Input_KeyDown(KEY_W)) position->y -= speed * dt;
}

int circleRect(CP_Vector *playerpos, float radius, float rx, float ry, float rw, float rh) {

	// temporary variables to set edges for testing
	float testX = playerpos->x;
	float testY = playerpos->y;

	// which edge is closest?
	if (playerpos->x < rx - rw/2)         testX = rx - rw/2;      // test left edge
	else if (playerpos->x > rx + rw/2) testX = rx + rw/2;   // right edge
	if (playerpos->y < ry - rh/2)         testY = ry - rh/2;      // top edge
	else if (playerpos->y > ry + rh/2) testY = ry + rh/2;   // bottom edge

	// get distance from closest edges
	float distX = playerpos->x - testX;
	float distY = playerpos->y - testY;
	float distance = (distX * distX) + (distY * distY);

	// if the distance is less than the radius, collision!
	if (distance <= radius*radius) {
		return 1;
	}
	return 0;
}