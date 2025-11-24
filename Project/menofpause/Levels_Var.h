#pragma once
// -----------------------------Gloomy's Escape----------------------------- //
// File:	Level_Var.h
// Authors:	[Men of Pause]
// Brief:	This file contains the structures, enumerations, and externals
//			that are critical for inter-gamestate computation. It acts as a
//			ledger that can be freely edited and accessed by all files that
//			include it
// 
// ------------------------------------------------------------------------- //

// ------INCLUDE FILES------------------------------------------------------ //

#include "cprocessing.h"

// ------STRUCTS------------------------------------------------------------ //

// general position struct
struct Position { 
	float x;
	float y;
	int print; //boolean to print asset (for keys)
};

// for portals
struct Portal {	
	struct Position position;
	struct Position destination;
	float cooldown;
};

// for portals with ID (using existing portal struct)
struct Portal_w_id {
	int id;
	struct Portal portals;
};

// CP_Vector struct with ID
struct obj {
	int id;
	CP_Vector position;
};

// collision struct for easier passing of collision computation from func to func
struct collision {
	int leftX;
	int rightX;
	int topY;
	int bottomY;
	int TR;
	int TL;
	int BR;
	int BL;
	int tileSize;
	float playerSize;
};

// ------ENUMERATIONS------------------------------------------------------- //

// for use in game asset arrays
enum { 
	Max_entity = 100,
	MAX_MAP_SIZE = 1000,
	Max_character = 19,
};

// for use within level editor and tester
enum levelstate{ 
	none =0,
	edit =1,
	tester =2,
};

// for use in anything related to the level map
enum state { 
	ground,		//0
	wall,		//1
	user,		//2
	gate,		//3
	key,		//4
	enemy,		//5
	end,		//6
	checkpoint,	//7
	portal,     //8
};

// ------EXTERNALS---------------------------------------------------------- //

// map info externs
extern int mapX, mapY, mapS;
extern int map[MAX_MAP_SIZE];
extern int usercount;
extern int keycount;
extern int gatecount;
extern int endcount;
extern int enemycount;
extern int checkpointcount;
extern int portalcount;
extern int playerkeys;

// asset externs
extern struct obj userinfo, gateinfo[Max_entity], endinfo;
extern struct Position keyinfo[Max_entity], checkpointinfo[Max_entity],spawnpos;
extern struct Portal portalinfo[Max_entity];
extern struct enemy enemyinfo[Max_entity];

// mapfile extern
extern char mapfilename[Max_character];
extern int levelstate;