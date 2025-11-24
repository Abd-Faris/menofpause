
// -----------------------------Gloomy's Escape----------------------------- //
// File:	control.c
// Authors:	[Men of Pause]
// Brief:	This file contains the function definitions involved in player 
//			movement and player-asset collision.
// 
// ------------------------------------------------------------------------- //


// ------INCLUDE FILES------------------------------------------------------ //
#include "cprocessing.h"
#include "Levels.h"		//home header file
#include "Levels_Var.h" //structs and enums

CP_Image playeridle, playerup, playerdown, playerleft, playerright, checkpointhit;
CP_Sound chkptSFX;
int cp_bool = 1;

// ------COMPUTATION-------------------------------------------------------- //

// ~ Brief:	Takes in a pointer to a collision struct and computes the coordinates
//			of the corners of a square on a grid. It stores the data within the 
//			coords to a member of the struct
void calcCorners(struct collision *pColl, int map[], int mapX, CP_Vector* player1) {
	//calc current corner bounds
	pColl->leftX = (int)(player1->x - (pColl->playerSize / 2.0)) / pColl->tileSize;
	pColl->rightX = (int)(player1->x + (pColl->playerSize / 2.0)) / pColl->tileSize;
	pColl->topY = (int)(player1->y - (pColl->playerSize / 2.0)) / pColl->tileSize;
	pColl->bottomY = (int)(player1->y + (pColl->playerSize / 2.0)) / pColl->tileSize;

	//determine data in corners, top bottom left right
	pColl->TR = map[pColl->topY * mapX + pColl->rightX];
	pColl->TL = map[pColl->topY * mapX + pColl->leftX];
	pColl->BR = map[pColl->bottomY * mapX + pColl->rightX];
	pColl->BL = map[pColl->bottomY * mapX + pColl->leftX];
}

int IsAreaClicked(float area_center_x, float area_center_y, float area_width, float area_height, float click_x, float click_y)
{
	float xmax = (area_center_x + area_width / 2); // max x value of rectangle
	float xmin = (area_center_x - area_width / 2); // min x value of rectangle
	float ymin = (area_center_y + area_height / 2); // max y value of rectangle
	float ymax = (area_center_y - area_height / 2); // min value of rectangle
	if (xmax >= click_x && click_x >= xmin) { // when cursor is within the x values of the rectangle
		if (ymax <= click_y && click_y <= ymin) { // when cursor is within the y values of the rectangle
			return 1;
		}
		else return 0;

	}
	else return 0;

}

// ------COLLISION DETECTION------------------------------------------------ //

// ~ Brief:	Detects if the player collides with a given lock and has the key 
//			needed to unlock it. It replaces the lock with a playable area if
//			the player has a lock.
void lock_collide(CP_Vector* player1, int mapS, int map[], int mapX, int* playerKeys) {
	if (!(*playerKeys)) return;

	//init tileS and playerS
	float tileS = (float)mapS;
	float playerS = 70.0f * (tileS / 100.0f);
	//init corner bounds of player
	int L_x, R_x, T_y, B_y;
	//calc current corner bounds
	L_x = (int)(player1->x - (playerS / 2.0)) / (int)tileS;
	R_x = (int)(player1->x + (playerS / 2.0)) / (int)tileS;
	T_y = (int)(player1->y - (playerS / 2.0)) / (int)tileS;
	B_y = (int)(player1->y + (playerS / 2.0)) / (int)tileS;

	//init num of corners intersect with lock
	int hit_lock = 0;

	//if corners collides with lock, increment count by 1
	if (map[T_y * mapX + R_x] == gate) ++hit_lock;
	if (map[T_y * mapX + L_x] == gate) ++hit_lock;
	if (map[B_y * mapX + R_x] == gate) ++hit_lock;
	if (map[B_y * mapX + L_x] == gate) ++hit_lock;

	//hit endpoint if count is 2 or more
	if (hit_lock >= 2) {
		//open gate
		map[T_y * mapX + R_x] = ground;
		map[T_y * mapX + L_x] = ground;
		map[B_y * mapX + R_x] = ground;
		map[B_y * mapX + L_x] = ground;
		(*playerKeys)--;
		
	}
}

// ~ Brief:	Detects if the player collides with a given checkpoint. Sets the
//			home coordinates to the center of the checkpoint square
void cp_collide(CP_Vector* player1, struct Position* home, int mapS, int map[], int mapX) {

	//init tileS and playerS
	float tileS = (float)mapS;
	float playerS = 70.0f * (tileS / 100.0f);
	//init corner bounds of player
	int L_x, R_x, T_y, B_y;
	//calc current corner bounds
	L_x = (int)(player1->x - (playerS / 2.0)) / (int)tileS;
	R_x = (int)(player1->x + (playerS / 2.0)) / (int)tileS;
	T_y = (int)(player1->y - (playerS / 2.0)) / (int)tileS;
	B_y = (int)(player1->y + (playerS / 2.0)) / (int)tileS;

	//init num of corners intersect with cp
	int hit_cp = 0;

	//if corners collides with cp, increment count by 1
	if (map[T_y * mapX + R_x] == checkpoint) ++hit_cp;
	if (map[T_y * mapX + L_x] == checkpoint) ++hit_cp;
	if (map[B_y * mapX + R_x] == checkpoint) ++hit_cp;
	if (map[B_y * mapX + L_x] == checkpoint) ++hit_cp;

	//end function computation if less than 1 corner intersect
	if (hit_cp < 1) {
		cp_bool = 1;
		return;
	}
	checkpointhit = CP_Image_Load("Assets/graphics/bluecheckpoint1.png");
	//set player home to x and y of cp
	//B_y * tileS
	//R_x * tileS
	if (map[T_y * mapX + R_x] == checkpoint) {
		home->x = R_x * tileS + (tileS / 2);
		home->y = T_y * tileS + (tileS / 2);
		CP_Image_Draw(checkpointhit, home->x, home->y, tileS, tileS, 255);
	}
	if (map[T_y * mapX + L_x] == checkpoint) {
		home->x = L_x * tileS + (tileS / 2);
		home->y = T_y * tileS + (tileS / 2);
		CP_Image_Draw(checkpointhit, home->x, home->y, tileS, tileS, 255);
	}
	if (map[B_y * mapX + R_x] == checkpoint) {
		home->x = R_x * tileS + (tileS / 2);
		home->y = B_y * tileS + (tileS / 2);
		CP_Image_Draw(checkpointhit, home->x, home->y, tileS, tileS, 255);
	}
	if (map[B_y * mapX + L_x] == checkpoint) {
		home->x = L_x * tileS + (tileS / 2);
		home->y = B_y * tileS + (tileS / 2);
		CP_Image_Draw(checkpointhit, home->x, home->y, tileS, tileS, 255);
	}
	if (cp_bool) {
		cp_bool = 0;
		//play sfx
		chkptSFX = CP_Sound_Load("Assets/sfx/chkpt.wav");
		CP_Sound_Play(chkptSFX);
	}
}

// ~ Brief:	Detects if the player collides with the endpoint. Triggers the next
//			level if 2 corners of the player are within the end point
void levelNext(CP_Vector* player1, int mapS, int map[], int mapX) {
	//init collision struct
	struct collision pColl;
	pColl.playerSize = (int)70.0f * (int)(mapS / 100.0f);
	pColl.tileSize = mapS;
	
	//calculate corners
	calcCorners(&pColl, map, mapX, player1);

	//init num of corners intersect with endpt
	int hit_end = 0;

	//if corners collides with endpt, increment count by 1
	if (pColl.TR == end) ++hit_end;
	if (pColl.TL == end) ++hit_end;
	if (pColl.BR == end) ++hit_end;
	if (pColl.BL == end) ++hit_end;

	//hit endpoint if count is 2 or more
	if (hit_end >= 2) {
		//trigger next level
		next_level();
	}
}
void levelNexttest(CP_Vector* player1, int mapS, int map[], int mapX) {
	//init collision struct
	struct collision pColl;
	pColl.playerSize = (int)70.0f * (int)(mapS / 100.0f);
	pColl.tileSize = mapS;

	//calculate corners
	calcCorners(&pColl, map, mapX, player1);

	//init num of corners intersect with endpt
	int hit_end = 0;

	//if corners collides with endpt, increment count by 1
	if (pColl.TR == end) ++hit_end;
	if (pColl.TL == end) ++hit_end;
	if (pColl.BR == end) ++hit_end;
	if (pColl.BL == end) ++hit_end;

	//hit endpoint if count is 2 or more
	if (hit_end >= 2) {
		//trigger next level
		CP_Engine_SetNextGameState(Level_Menu_Init, Level_Menu_Update, Level_Menu_Exit);
	}
}

// ~ Brief:	Handles player movement and player-wall collision. Prints direction
//			specific sprites
void playerGame(CP_Vector* player1, int mapS, int map[], int mapX, int* playerkeys) {
	//init collision struct
	struct collision pColl;
	pColl.playerSize = (int)70.0f * (int)(mapS / 100.0f);
	pColl.tileSize = mapS;

	//loads player sprites
	playeridle = CP_Image_Load("Assets/graphics/player idle.png");
	playerright = CP_Image_Load("Assets/graphics/player right.png");
	playerleft = CP_Image_Load("Assets/graphics/player left.png");
	playerdown = CP_Image_Load("Assets/graphics/player down.png");
	playerup = CP_Image_Load("Assets/graphics/player up.png");

	CP_Settings_ImageMode(CP_POSITION_CENTER);

	//prints player
	//CP_Image_Draw(playeridle, player1->x, player1->y, pColl.playerSize, pColl.playerSize, 255);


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
	case 0: CP_Image_Draw(playeridle, player1->x, player1->y, (float)pColl.playerSize, (float)pColl.playerSize, 255); break;
	case 1: CP_Image_Draw(playerright, player1->x, player1->y, (float)pColl.playerSize, (float)pColl.playerSize, 255); break;
	case 2: CP_Image_Draw(playerleft, player1->x, player1->y, (float)pColl.playerSize, (float)pColl.playerSize, 255); break;
	case 3: CP_Image_Draw(playerdown, player1->x, player1->y, (float)pColl.playerSize, (float)pColl.playerSize, 255); break;
	case 4: CP_Image_Draw(playerup, player1->x, player1->y, (float)pColl.playerSize, (float)pColl.playerSize, 255); break;
	}



	float dt = CP_System_GetDt(); // finds deltatime
	int speed_scalar = 1;
	int diff = game_difficulty();
	if (diff > 0) {
		speed_scalar *= (int)2.0f;
	}

	int speed = (int)((300 * (pColl.tileSize / 100.0f)) * (speed_scalar));//defines speed with respect to map scale

	//init dy and dx (velocity vectors)
	float dx = 0, dy = 0;
	//handle change in x and y (movement)
	if (CP_Input_KeyDown(KEY_D)) dx += speed * dt;  // Right
	if (CP_Input_KeyDown(KEY_A)) dx -= speed * dt;  // Left
	if (CP_Input_KeyDown(KEY_S)) dy += speed * dt;  // Down
	if (CP_Input_KeyDown(KEY_W)) dy -= speed * dt;  // Up

	//move x by dx first
	player1->x += dx;

	//detect gate collision first
	lock_collide(player1, mapS, map, mapX, playerkeys);

	//calculate corners
	calcCorners(&pColl, map, mapX, player1);

	//determine collision booleans for corners
	//1 if hits wall [1] or hits lock [3] without key
	int boolTR = (pColl.TR == wall) || (pColl.TR == gate);
	int boolTL = (pColl.TL == wall) || (pColl.TL == gate);
	int boolBR = (pColl.BR == wall) || (pColl.BR == gate);
	int boolBL = (pColl.BL == wall) || (pColl.BL == gate);

	//resolve x axis collision using AABB
	//D MOVEMENT RIGHT
	//if wall is present on the right of TR || BR corners
	if (dx > 0 && (boolTR || boolBR)) {
		//push player back to playable area
		//(tileLength * x tiles) - half player size - 0.1f
		player1->x = (float)((pColl.rightX * pColl.tileSize) - (pColl.playerSize / 2.0) - 0.001f);
		//reset dx
		dx = 0;
	}
	//A MOVEMENT LEFT
	//if wall is present on the left of TL || BL corners
	if (dx < 0 && (boolTL || boolBL)) {
		//push player back to playable area
		player1->x = (float)(((pColl.leftX + 1) * pColl.tileSize) + (pColl.playerSize / 2.0) + 0.001f);
		//resets dx
		dx = 0;
	}

	//move y by dy
	player1->y += dy;

	//detect gate collision first
	lock_collide(player1, mapS, map, mapX, playerkeys);

	//calculate corners
	calcCorners(&pColl, map, mapX, player1);

	//determine collision booleans for corners
	//1 if hits wall [1] or hits lock [3] without key
	boolTR = (pColl.TR == wall) || (pColl.TR == gate);
	boolTL = (pColl.TL == wall) || (pColl.TL == gate);
	boolBR = (pColl.BR == wall) || (pColl.BR == gate);
	boolBL = (pColl.BL == wall) || (pColl.BL == gate);

	//resolve y axis collision using AABB
	//S MOVEMENT DOWN
	//if wall is present in front of BL || BR corners
	if (dy > 0 && (boolBL || boolBR)) {
		//push player back to playable area
		player1->y = (float)((pColl.bottomY * pColl.tileSize) - (pColl.playerSize / 2.0) - 0.001f);
		dy = 0;
		//player1->y -= speed * CP_System_GetDt();
	}
	//W MOVEMENT UP
	//if wall is present in front of TL || TR corners
	if (dy < 0 && (boolTL || boolTR)) {
		//push player back to playable area
		player1->y = (float)((pColl.bottomY * pColl.tileSize) + (pColl.playerSize / 2.0) + 0.001f);
		dy = 0;
		//player1->y += speed * CP_System_GetDt();
	}
}



//TO BE DELETED
void movePlayer(float *posX, float *posY) {
	float dt = CP_System_GetDt();
	float speed = 300;
	if (CP_Input_KeyDown(KEY_D)) *posX += speed * dt;
	if (CP_Input_KeyDown(KEY_A)) *posX -= speed * dt;
	if (CP_Input_KeyDown(KEY_S)) *posY += speed * dt;
	if (CP_Input_KeyDown(KEY_W)) *posY -= speed * dt;
}

//TO BE DELETED
void movePlayerV(CP_Vector *position) {
	float dt = CP_System_GetDt();
	float speed = 300;
	if (CP_Input_KeyDown(KEY_D)) position->x += speed * dt;
	if (CP_Input_KeyDown(KEY_A)) position->x -= speed * dt;
	if (CP_Input_KeyDown(KEY_S)) position->y += speed * dt;
	if (CP_Input_KeyDown(KEY_W)) position->y -= speed * dt;
}

//TO BE DELETED
void player(CP_Vector* player1, int mapS, int map[], int mapX) {
	//init tileS and playerS
	float tileS = (float)mapS;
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
	int speed = (int)(300 * (tileS / 100.0f)); //defines speed with respect to map scale

	//init corner bounds of player
	int L_x, R_x, T_y, B_y;

	//init dy and dx (velocity vectors)
	float dx = 0, dy = 0;
	//handle change in x and y (movement)
	if (CP_Input_KeyDown(KEY_D)) dx += speed * dt;  // Right
	if (CP_Input_KeyDown(KEY_A)) dx -= speed * dt;  // Left
	if (CP_Input_KeyDown(KEY_S)) dy += speed * dt;  // Down
	if (CP_Input_KeyDown(KEY_W)) dy -= speed * dt;  // Up

	//move x by dx first
	player1->x += dx;

	//calc current corner bounds
	L_x = (int)(player1->x - (playerS / 2.0)) / (int)tileS;
	R_x = (int)(player1->x + (playerS / 2.0)) / (int)tileS;
	T_y = (int)(player1->y - (playerS / 2.0)) / (int)tileS;
	B_y = (int)(player1->y + (playerS / 2.0)) / (int)tileS;
	
	//determine data in corners, top bottom left right
	int TR = map[(T_y * mapX + R_x)];
	int TL = map[(T_y * mapX + L_x)];
	int BR = map[(B_y * mapX + R_x)];
	int BL = map[(B_y * mapX + L_x)];

	//determine collision booleans for corners
	//1 if hits wall [1] or hits lock [3] without key
	int boolTR = (TR == wall) || (TR == gate);
	int boolTL = (TL == wall) || (TL == gate);
	int boolBR = (BR == wall) || (BR == gate);
	int boolBL = (BL == wall) || (BL == gate);

	//resolve x axis collision using AABB

	

	//D MOVEMENT RIGHT
	//if wall is present on the right of TR || BR corners
	if (dx > 0 && (boolTR || boolBR)) {
		//push player back to playable area
		//(tileLength * x tiles) - half player size - 0.1f
		player1->x = (float)((R_x * tileS) - (playerS / 2.0) - 0.001f);
		//reset dx
		dx = 0;
	}
	//A MOVEMENT LEFT
	//if wall is present on the left of TL || BL corners
	if (dx < 0 && ((map[T_y * mapX + L_x] == wall) || (map[B_y * mapX + L_x] == wall))) {
		//push player back to playable area
		player1->x = (float)(((L_x + 1) * tileS) + (playerS / 2.0) + 0.001f);
		//resets dx
		dx = 0;
	}

	//move y by dy
	player1->y += dy;

	//calc current corner bounds
	L_x = (int)(player1->x - (playerS / 2.0)) / (int)tileS;
	R_x = (int)(player1->x + (playerS / 2.0)) / (int)tileS;
	T_y = (int)(player1->y - (playerS / 2.0)) / (int)tileS;
	B_y = (int)(player1->y + (playerS / 2.0)) / (int)tileS;

	//resolve y axis collision using AABB
	//S MOVEMENT DOWN
	//if wall is present in front of BL || BR corners
	if (dy > 0 && ((map[B_y * mapX + L_x] == wall) || (map[B_y * mapX + R_x] == wall))) {
		//push player back to playable area
		player1->y = (float)((B_y * tileS) - (playerS / 2.0) - 0.001f);
		dy = 0;
		//player1->y -= speed * CP_System_GetDt();
	}
	//W MOVEMENT UP
	//if wall is present in front of TL || TR corners
	if (dy < 0 && ((map[T_y * mapX + L_x] == wall) || (map[T_y * mapX + R_x] == wall))) {
		//push player back to playable area
		player1->y = (float)((B_y * tileS) + (playerS / 2.0) + 0.001f);
		dy = 0;
		//player1->y += speed * CP_System_GetDt();
	}
}

