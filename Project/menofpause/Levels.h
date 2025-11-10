


//Level_Menu.c
void Level_Menu_Init(void);
void Level_Menu_Update(void);
void Level_Menu_Exit(void);

//Level_editor.c
void Level_editor_Init(void);
void Level_editor_Update(void);
void Level_editor_Exit(void);

//game-level.c
void lock_collide(CP_Vector* player1, int mapS, int map[], int mapX, int* playerKeys);
void drawmap(int map[], int* mapX, int* mapY, int* mapS);
void drawkey(CP_Vector* key, int* mapS);
void drawkeygame(CP_Vector* player, struct Position* key, int* mapS, int *playerKeys);
void drawkeyabove(CP_Vector* key, int* mapS);
void drawportal(CP_Vector* playerpos, struct Portal port[], int size, int mapS, int* cooldown);

void drawgate(CP_Vector* gate, int* mapS); 
void drawgend(CP_Vector* end, int* mapS); 
void drawgportal(CP_Vector* portal, int* mapS); 
void drawportalkey(CP_Vector* key, int* mapS);

//Level_master.c
void Level_master_Init(void);
void Level_master_Update(void);
void Level_master_Exit(void);
struct Position* fetchHome(void);
void next_level(void);
void next_screen(int num);
void reset_game(void);
void player_death(CP_Vector* playerpos, struct Position keys[], int keysize, int *playerkeys);
void difficulty(int game_diff);
int game_difficulty(void);
//void timer(float x, float y);
void death_count(void);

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