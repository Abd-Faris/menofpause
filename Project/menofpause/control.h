// -----------------------------Gloomy's Escape----------------------------- //
// File:	control.h
// Authors:	[Men of Pause]
// Brief:	This file contains the function declarations involved in player 
//			movement and collision.
// 
// ------------------------------------------------------------------------- //

#pragma once
void lock_collide(CP_Vector* player1, int mapS, int map[], int mapX, int* playerKeys);
void cp_collide(CP_Vector* player1, struct Position* home, int mapS, int map[], int mapX);
void levelNext(CP_Vector* player1, int mapS, int map[], int mapX);
void levelNexttest(CP_Vector* player1, int mapS, int map[], int mapX);
void player(CP_Vector* player1, int mapS, int map[], int mapX);
void playerGame(CP_Vector* player1, int mapS, int map[], int mapX, int* playerkeys);
void movePlayer(float* posX, float* posY);
void movePlayerV(CP_Vector* position);
int IsAreaClicked(float area_center_x, float area_center_y, float area_width, float area_height, float click_x, float click_y);
