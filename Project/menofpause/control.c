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

	// x = index % 16
	// y = index / 16

	//x axis movement
	if (CP_Input_KeyDown(KEY_D)) player1->x += speed * CP_System_GetDt(); //D, right
	if (CP_Input_KeyDown(KEY_A)) player1->x -= speed * CP_System_GetDt(); //A, left
	if (CP_Input_KeyDown(KEY_S)) player1->y += speed * CP_System_GetDt(); //S, down
	if (CP_Input_KeyDown(KEY_W)) player1->y -= speed * CP_System_GetDt(); //W, up

	//x axis collision detection using SAT
	
	//D MOVEMENT RIGHT
	//if wall is present in front of TR || BR corners
	if ((map[T_y * mapX + R_x] == 1) || (map[B_y * mapX + R_x] == 1)) {
		//push player back to playable area
		//(tileLength * x tiles) - half player size - 0.1f
		//player1->x = (R_x * 100) - 35 - 0.1f;
		player1->x -= speed * CP_System_GetDt();
	}
	//A MOVEMENT LEFT
	//if wall is present in front of TL || BL corners
	if ((map[T_y * mapX + L_x] == 1) || (map[B_y * mapX + L_x] == 1)) {
		//push player back to playable area
		player1->x += speed * CP_System_GetDt();
	}
	//S MOVEMENT DOWN
	//if wall is present in front of BL || BR corners
	if ((map[B_y * mapX + L_x] == 1) || (map[B_y * mapX + R_x] == 1)) {
		//push player back to playable area
		player1->y -= speed * CP_System_GetDt();
	}
	//W MOVEMENT UP
	//if wall is present in front of TL || TR corners
	if ((map[T_y * mapX + L_x] == 1) || (map[T_y * mapX + R_x] == 1)) {
		//push player back to playable area
		player1->y += speed * CP_System_GetDt();
	}

	//if wall is present in front of TR && BR corners
	if ((map[T_y * mapX + R_x] == 1) && (map[B_y * mapX + R_x] == 1)) {
		//push player back to playable area
		//(tileLength * x tiles) - half player size - 0.1f
		//player1->x = (R_x * 100) - 35 - 0.1f;
		player1->x -= speed * CP_System_GetDt();
	}

	//if wall is present in front of TL && BL corners
	if ((map[T_y * mapX + L_x] == 1) && (map[B_y * mapX + L_x] == 1)) {
		//push player back to playable area
		player1->x += speed * CP_System_GetDt();
	}
	
	//if wall is present in front of BL && BR corners
	if ((map[B_y * mapX + L_x] == 1) && (map[B_y * mapX + R_x] == 1)) {
		//push player back to playable area
		player1->y -= speed * CP_System_GetDt();
	}

	//if wall is present in front of TL && TR corners
	if ((map[T_y * mapX + L_x] == 1) && (map[T_y * mapX + R_x] == 1)) {
		//push player back to playable area
		player1->y += speed * CP_System_GetDt();
	}

	/*
	if (CP_Input_KeyTriggered(KEY_D) || CP_Input_KeyDown(KEY_D)) { // moves right when d pressed or held

		if ((map[T_y * mapX + R_x] == 0) && (map[B_y * mapX + R_x] == 0)) {
			player1->x += speed * CP_System_GetDt();
		}
		else {
			float posx = ((T_y * mapX + mx) % 16) * 100;
			player1->x = (player1->x < posx) ? player1->x : posx +50;
		}
	}

	if (CP_Input_KeyTriggered(KEY_A) || CP_Input_KeyDown(KEY_A)) { // moves left when a pressed or held
	
			if ((map[T_y * mapX + L_x] == 0) && (map[B_y * mapX + L_x] == 0)) {
				player1->x -= speed * CP_System_GetDt();
			}

	}

	if (CP_Input_KeyTriggered(KEY_S) || CP_Input_KeyDown(KEY_S)) { // moves down when s pressed or held
			if ((map[B_y * mapX + L_x] == 0) && (map[B_y * mapX + R_x] == 0)) {
				player1->y += speed * CP_System_GetDt();
			}
		
	}

	if (CP_Input_KeyTriggered(KEY_W) || CP_Input_KeyDown(KEY_W)) { // moves up when w pressed or held
			if ((map[T_y * mapX + L_x] == 0) && (map[T_y * mapX + R_x] == 0)) {
				player1->y -= speed * CP_System_GetDt();
			}
	}*/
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