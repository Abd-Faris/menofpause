#pragma once
#include "cprocessing.h"
//structs
struct Position {
	float x;
	float y;
	int print; //boolean to print asset
};
struct Portal {
	struct Position position;
	struct Position destination;
	float cooldown;
};
struct Portal_w_id {
	int id;
	struct Portal portals;
};
struct obj {
	int id;
	CP_Vector position;
};
struct collision {	//struct 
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
//enums
enum {
	Max_entity = 100,
	MAX_MAP_SIZE = 1000,
	Max_character = 19,
};
enum levelstate{
	none =0,
	edit =1,
	tester =2,
};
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

//externs
//map info externs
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


//asset externs
extern struct obj userinfo, gateinfo[Max_entity], endinfo;
extern struct Position keyinfo[Max_entity], checkpointinfo[Max_entity],spawnpos;
extern struct Portal portalinfo[Max_entity];
extern struct enemy enemyinfo[Max_entity];
//mapfile extern
extern char mapfilename[Max_character];
extern int levelstate;