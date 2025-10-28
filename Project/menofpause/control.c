#include "cprocessing.h"
#include "Levels.h"

// use a CP_Vector thx
void player(CP_Vector* player1, int map[], int mapX) {

	CP_Color blue = CP_Color_Create(0, 0, 255, 255);

	CP_Settings_Fill(blue);
	CP_Settings_RectMode(CP_POSITION_CENTER);
	CP_Graphics_DrawRect(player1->x, player1->y, 70.0f, 70.0f);


	float dt = CP_System_GetDt(); // finds deltatime

	int speed = 300;
	int mx, my, mp, mx_oP, my_oP, mx_oN, my_oN, offset;// this stuff checks if there is a tile that is white or black and resets it to starting position
	mx = player1->x / 100;
	my = player1->y / 100;
	offset = 50;// offset is slightly more than half the palyer length
	mx_oP = (player1->x + offset) / 100;
	my_oP = (player1->y + offset) / 100;
	mx_oN = (player1->x - offset) / 100;
	my_oN = (player1->y - offset) / 100;

	//init corner bounds of player
	int L_x, R_x, T_y, B_y;

	//fetch movement booleans
	//axis* move = fetchMove();

	//init dy and dx (velocity vectors)
	int dx = 0, dy = 0;
	//handle change in x and y (movement)
	if (CP_Input_KeyDown(KEY_D)) dx += speed * dt;  // Right
	if (CP_Input_KeyDown(KEY_A)) dx -= speed * dt;  // Left
	if (CP_Input_KeyDown(KEY_S)) dy += speed * dt;  // Down
	if (CP_Input_KeyDown(KEY_W)) dy -= speed * dt;  // Up

	//move x by dx first
	player1->x += dx;

	//calc current corner bounds
	L_x = (player1->x - 35) / 100;
	R_x = (player1->x + 35) / 100;
	T_y = (player1->y - 35) / 100;
	B_y = (player1->y + 35) / 100;

	//resolve x axis collision using AABB

	//D MOVEMENT RIGHT
	//if wall is present on the right of TR || BR corners
	if (dx > 0 && ((map[T_y * mapX + R_x] == 1) || (map[B_y * mapX + R_x] == 1))) {
		//push player back to playable area
		//(tileLength * x tiles) - half player size - 0.1f
		player1->x = (R_x * 100) - 35 - 0.001f;
		//reset dx
		dx = 0;
	}
	//A MOVEMENT LEFT
	//if wall is present on the left of TL || BL corners
	if (dx < 0 && ((map[T_y * mapX + L_x] == 1) || (map[B_y * mapX + L_x] == 1))) {
		//push player back to playable area
		player1->x = ((L_x + 1) * 100) + 35 + 0.001f;
		//resets dx
		dx = 0;
	}

	//move y by dy
	player1->y += dy;

	//calc corner bounds again
	L_x = (player1->x - 35) / 100;
	R_x = (player1->x + 35) / 100;
	T_y = (player1->y - 35) / 100;
	B_y = (player1->y + 35) / 100;

	//resolve y axis collision using AABB
	//S MOVEMENT DOWN
	//if wall is present in front of BL || BR corners
	if (dy > 0 && ((map[B_y * mapX + L_x] == 1) || (map[B_y * mapX + R_x] == 1))) {
		//push player back to playable area
		player1->y = (B_y * 100) - 35 - 0.001f;
		dy = 0;
		//player1->y -= speed * CP_System_GetDt();
	}
	//W MOVEMENT UP
	//if wall is present in front of TL || TR corners
	if (dy < 0 && ((map[T_y * mapX + L_x] == 1) || (map[T_y * mapX + R_x] == 1))) {
		//push player back to playable area
		player1->y = (B_y * 100) + 35 + 0.001f;
		dy = 0;
		//player1->y += speed * CP_System_GetDt();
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

/*int collision(CP_Vector* playerpos, int map[]) {

	
}*/