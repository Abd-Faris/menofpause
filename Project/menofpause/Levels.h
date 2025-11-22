#pragma once
// -----------------------------Gloomy's Escape----------------------------- //
// File:	Levels.h
// Authors:	[Men of Pause]
// Brief:	This file contains the function declarations of any and all files
//			that deal with the game levels. It includes drawing game assets
//			onto the map, storing data to be read later by other functions, etc
// 
// ------------------------------------------------------------------------- //

//Level_Menu.c
void Level_Menu_Init(void);
void Level_Menu_Update(void);
void Level_Menu_Exit(void);

//Level_Menu_Size
void Level_Menu_Size_Init(void);
void Level_Menu_Size_Update(void);
void Level_Menu_Size_Exit(void);

//Level_Menu_Size
void Level_editor_select_Init(void);
void Level_editor_select_Update(void);
void Level_editor_select_Exit(void);

//Level_editor.c
void Level_editor_Init(void);
void Level_editor_Update(void);
void Level_editor_Exit(void);

//game-level.c - DRAWING
//void lock_collide(CP_Vector* player1, int mapS, int map[], int mapX, int* playerKeys);
void drawmap(int map[], int* mapX, int* mapY, int* mapS);
void drawmap_Wall_floor(int map[], int* mapX, int* mapY, int* mapS);
void drawkey(CP_Vector* key, int* mapS);
void drawkeygame(CP_Vector* player, struct Position* key, int* mapS, int *playerKeys);
void drawkeyabove(CP_Vector* key, int* mapS);
void drawgate(CP_Vector* gate, int* mapS); 
void drawcheckpoint(struct Position* end, int* mapS);
void drawgend(CP_Vector* end, int* mapS); 
void drawportal(CP_Vector* playerpos, struct Portal port[], int size, int mapS, float* cooldown);
int escape(BOOL* isMenu, CP_Vector* playerpos);
void drawportalkey(struct Position* key, int* mapS);

//Level_master.c - GAME STATE CONFIGURATION
void Level_master_Init(void);
void Level_master_Update(void);
void Level_master_Exit(void);
struct Position* fetchHome(void);
void next_level(void);
void next_screen(int num);
void reset_game(void);
void player_death(CP_Vector* playerpos, struct Position keys[], int keysize, int *playerkeys);
void player_deathtest(CP_Vector* playerpos, struct Position* spawn, struct Position keys[], int keysize, int* playerkeys);
void difficulty(int game_diff);
int game_difficulty(void);
void timer(void);
void death_count(void);
void level_display(void);

//Level_Test.c
void Level_Test_Init(void);
void Level_Test_Update(void);
void Level_Test_Exit(void);

//Level_1.c
void Level_1_Init(void);
void Level_1_Update(void);
void Level_1_Exit(void);

//Level_2.c
void Level_2_Init(void);
void Level_2_Update(void);
void Level_2_Exit(void);

//Level_3.c
void Level_3_Init(void);
void Level_3_Update(void);
void Level_3_Exit(void);

//Level_4.c
void Level_4_Init(void);
void Level_4_Update(void);
void Level_4_Exit(void);

//Level_5.c
void Level_5_Init(void);
void Level_5_Update(void);
void Level_5_Exit(void);

//Level_6.c
void Level_6_Init(void);
void Level_6_Update(void);
void Level_6_Exit(void);

//Level_7.c
void Level_7_Init(void);
void Level_7_Update(void);
void Level_7_Exit(void);

//Level_8.c
void Level_8_Init(void);
void Level_8_Update(void);
void Level_8_Exit(void);

//Level_9.c
void Level_9_Init(void);
void Level_9_Update(void);
void Level_9_Exit(void);

//Level_10.c
void Level_10_Init(void);
void Level_10_Update(void);
void Level_10_Exit(void);

//Level_11.c
void Level_11_Init(void);
void Level_11_Update(void);
void Level_11_Exit(void);

//Level_12.c
void Level_12_Init(void);
void Level_12_Update(void);
void Level_12_Exit(void);

//Level_13.c
void Level_13_Init(void);
void Level_13_Update(void);
void Level_13_Exit(void);

//Level_14.c
void Level_14_Init(void);
void Level_14_Update(void);
void Level_14_Exit(void);

//Level_15.c
void Level_15_Init(void);
void Level_15_Update(void);
void Level_15_Exit(void);
