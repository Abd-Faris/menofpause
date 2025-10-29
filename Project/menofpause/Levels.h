//Level_Menu.c
void Level_Menu_Init(void);
void Level_Menu_Update(void);
void Level_Menu_Exit(void);
typedef struct {
	int right;
	int left;
	int down;
	int up;
} axis;
axis *fetchMove(void);
void resetMove(void);


//Level_editor.c
void Level_editor_Init(void);
void Level_editor_Update(void);
void Level_editor_Exit(void);

//game-level.c
void drawmap(int map[], int* mapX, int* mapY, int* mapS);
void drawkey(CP_Vector* key);
void drawgate(CP_Vector* gate); 
void drawgend(CP_Vector* end); 
void drawgportal(CP_Vector* portal); 
void drawportalkey(CP_Vector* key);

//Level_master.c
void Level_master_Init(void);
void Level_master_Update(void);
void Level_master_Exit(void);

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