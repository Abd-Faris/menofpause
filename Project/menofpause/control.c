#include "cprocessing.h"
#include "Levels.h"
#include "Levels_Var.h"

CP_Image playeridle, playerup, playerdown, playerleft, playerright;

//detects player collision with gate and deletes it if player has a key
void key_collide(CP_Vector* player1, int mapS, int map[], int mapX) {

	//if (!hasKey()) return 0;

	//init tileS and playerS
	float tileS = mapS;
	float playerS = 70.0f * (tileS / 100.0f);
	//init corner bounds of player
	int L_x, R_x, T_y, B_y;
	//calc current corner bounds
	L_x = (int)(player1->x - (playerS / 2.0)) / tileS;
	R_x = (int)(player1->x + (playerS / 2.0)) / tileS;
	T_y = (int)(player1->y - (playerS / 2.0)) / tileS;
	B_y = (int)(player1->y + (playerS / 2.0)) / tileS;

	//if any corner collides with key, convert to playable area
	//NOT WORKING: skips if statement despite being true
	if (map[T_y * mapX + R_x] == 4) map[T_y * mapX + R_x] == 6;
	if (map[T_y * mapX + L_x] == 4) map[T_y * mapX + L_x] == 6;
	if (map[B_y * mapX + R_x] == 4) map[B_y * mapX + R_x] == 6;
	if (map[B_y * mapX + R_x] == 4) map[B_y * mapX + R_x] == 6;
}

//detects player collision with end point and triggers next level
void levelNext(CP_Vector* player1, int mapS, int map[], int mapX) {
	//init tileS and playerS
	float tileS = mapS;
	float playerS = 70.0f * (tileS/100.0f);
	//init corner bounds of player
	int L_x, R_x, T_y, B_y;
	//calc current corner bounds
	L_x = (int)(player1->x - (playerS / 2.0)) / tileS;
	R_x = (int)(player1->x + (playerS / 2.0)) / tileS;
	T_y = (int)(player1->y - (playerS / 2.0)) / tileS;
	B_y = (int)(player1->y + (playerS / 2.0)) / tileS;

	//init num of corners intersect with endpt
	int hit_end = 0;

	//if corners collides with endpt, increment count by 1
	if (map[T_y * mapX + R_x] == 5) ++hit_end;
	if (map[T_y * mapX + L_x] == 5) ++hit_end;
	if (map[B_y * mapX + R_x] == 5) ++hit_end;
	if (map[B_y * mapX + R_x] == 5) ++hit_end;

	//hit endpoint if count is 2 or more
	if (hit_end > 1) {
		//trigger next level
		next_level();
	}
}

// use a CP_Vector thx, mapS=100 for 16x9 grid
void player(CP_Vector* player1, int mapS, int map[], int mapX) {
	//init tileS and playerS
	float tileS = mapS;
	float playerS = 70.0f * (tileS / 100.0f);

	//prints player
	playeridle = CP_Image_Load("Assets/graphics/player idle.png");
	playerright = CP_Image_Load("Assets/graphics/player right.png");
	playerleft = CP_Image_Load("Assets/graphics/player left.png");
	playerdown = CP_Image_Load("Assets/graphics/player down.png");
	playerup = CP_Image_Load("Assets/graphics/player up.png");

	CP_Settings_ImageMode(CP_POSITION_CENTER);
	CP_Image_Draw(playeridle, player1->x, player1->y, playerS, playerS, 255);


	//player movement
	int playerpng = 0;

	if (CP_Input_KeyDown(KEY_D)) {
		playerpng = 1;
	}
	else if (CP_Input_KeyDown(KEY_A)) {
		playerpng = 2;
	}
	else if (CP_Input_KeyDown(KEY_S)) {
		playerpng = 3;
	}
	else if (CP_Input_KeyDown(KEY_W)) {
		playerpng = 4;
	}
	else { playerpng = 0; }

	switch (playerpng) {
		case 0: CP_Image_Draw(playeridle, player1->x, player1->y, playerS, playerS, 255); break;
		case 1: CP_Image_Draw(playerright, player1->x, player1->y, playerS, playerS, 255); break;
		case 2: CP_Image_Draw(playerleft, player1->x, player1->y, playerS, playerS, 255); break;
		case 3: CP_Image_Draw(playerdown, player1->x, player1->y, playerS, playerS, 255); break;
		case 4: CP_Image_Draw(playerup, player1->x, player1->y, playerS, playerS, 255); break;
	}


	//CP_Color blue = CP_Color_Create(0, 0, 255, 255);
	//CP_Settings_Fill(blue);
	//CP_Settings_RectMode(CP_POSITION_CENTER);
	//CP_Graphics_DrawRect(player1->x, player1->y, playerS, playerS);

	float dt = CP_System_GetDt(); // finds deltatime
	int speed = 300 * (tileS / 100.0f); //defines speed with respect to map scale

	//init corner bounds of player
	int L_x, R_x, T_y, B_y;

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
	L_x = (int)(player1->x - (playerS / 2.0)) / tileS;
	R_x = (int)(player1->x + (playerS / 2.0)) / tileS;
	T_y = (int)(player1->y - (playerS / 2.0)) / tileS;
	B_y = (int)(player1->y + (playerS / 2.0)) / tileS;

	//resolve x axis collision using AABB

	//D MOVEMENT RIGHT
	//if wall is present on the right of TR || BR corners
	if (dx > 0 && ((map[T_y * mapX + R_x] == 1) || (map[B_y * mapX + R_x] == 1))) {
		//push player back to playable area
		//(tileLength * x tiles) - half player size - 0.1f
		player1->x = (R_x * tileS) - (playerS / 2.0) - 0.001f;
		//reset dx
		dx = 0;
	}
	//A MOVEMENT LEFT
	//if wall is present on the left of TL || BL corners
	if (dx < 0 && ((map[T_y * mapX + L_x] == 1) || (map[B_y * mapX + L_x] == 1))) {
		//push player back to playable area
		player1->x = ((L_x + 1) * tileS) + (playerS / 2.0) + 0.001f;
		//resets dx
		dx = 0;
	}

	//move y by dy
	player1->y += dy;

	//calc current corner bounds
	L_x = (int)(player1->x - (playerS / 2.0)) / tileS;
	R_x = (int)(player1->x + (playerS / 2.0)) / tileS;
	T_y = (int)(player1->y - (playerS / 2.0)) / tileS;
	B_y = (int)(player1->y + (playerS / 2.0)) / tileS;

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