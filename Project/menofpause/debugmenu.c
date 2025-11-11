#include "cprocessing.h"
#include "utils.h"

#include "newmainmenu.h"
#include "keylock.h"
#include "test_util.h"
#include "credits.h"
#include "lose.h"

CP_Font myFont;
CP_Vector button3, buttonA, buttonB, buttonC, buttonD, buttonE, buttonF, buttonG, buttonH, buttonI, buttonJ, buttonK, buttonL, buttonM, buttonN, buttonO;
CP_Sound goofyahh = NULL;

//declaration (we need this trust)
void debug_Exit(void);
void print_Button(int posX, int posY, int sizeX, int sizeY, char const* text);
void triggerMenu(void);

void debug_Menu_Init(void)
{
	myFont = CP_Font_Load("Assets/Exo2-Regular.ttf"); // load font

	CP_Settings_RectMode(CP_POSITION_CENTER); // draws rectangle from its center

	CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER, CP_TEXT_ALIGN_V_BASELINE); // aligns text

	CP_Settings_TextSize(CP_System_GetWindowWidth() / 20.0f); // text size
	
	//---------------BUTTON LOCATIONS---------------------
	buttonA = CP_Vector_Set(225, 75);
	buttonB = CP_Vector_Set(650, 75);
	buttonC = CP_Vector_Set(1075, 75);
	buttonD = CP_Vector_Set(225, 200);
	buttonE = CP_Vector_Set(650, 200);
	buttonF = CP_Vector_Set(1075, 200);
	buttonG = CP_Vector_Set(225, 325);
	buttonH = CP_Vector_Set(650, 325);
	buttonI = CP_Vector_Set(1075, 325);
	buttonJ = CP_Vector_Set(225, 450);
	buttonK = CP_Vector_Set(650, 450);
	buttonL = CP_Vector_Set(1075, 450);
	buttonM = CP_Vector_Set(225, 575);
	buttonN = CP_Vector_Set(650, 575);
	buttonO = CP_Vector_Set(1075, 575);

	button3 = CP_Vector_Set(1425, 450);

	//music assets
	goofyahh = CP_Sound_LoadMusic("Assets/goofyahh.wav");
	CP_Sound_PlayMusic(goofyahh);
}

void debug_Menu_Update(void)
{
	CP_Graphics_ClearBackground(CP_Color_Create(150, 150, 150, 255)); // makes background grey

	CP_Font_Set(myFont); // sets the font
	
	//-------------PRINTS ALL BUTTONS--------------------
	print_Button(buttonA.x, buttonA.y, 400, 100, "Keylock");
	print_Button(buttonB.x, buttonB.y, 400, 100, "Flip Screen");
	print_Button(buttonC.x, buttonC.y, 400, 100, "credits");
	print_Button(buttonD.x, buttonD.y, 400, 100, "placeholder");
	print_Button(buttonE.x, buttonE.y, 400, 100, "placeholder");
	print_Button(buttonF.x, buttonF.y, 400, 100, "placeholder");
	print_Button(buttonG.x, buttonG.y, 400, 100, "placeholder");
	print_Button(buttonH.x, buttonH.y, 400, 100, "placeholder");
	print_Button(buttonI.x, buttonI.y, 400, 100, "placeholder");
	print_Button(buttonJ.x, buttonJ.y, 400, 100, "placeholder");
	print_Button(buttonK.x, buttonK.y, 400, 100, "placeholder");
	print_Button(buttonL.x, buttonL.y, 400, 100, "placeholder");
	print_Button(buttonM.x, buttonM.y, 400, 100, "placeholder");
	print_Button(buttonN.x, buttonN.y, 400, 100, "placeholder");
	print_Button(buttonO.x, buttonO.y, 400, 100, "placeholder");

	print_Button(button3.x, button3.y, 250, 850, "Return"); //return button
	
	//i shifted the huge ass code wall to the bottom LMAO.
	//if youre adding a new sandbox, add your init, update, exit to the function below
	if (CP_Input_MouseTriggered(MOUSE_BUTTON_LEFT)) triggerMenu();
}

void debug_Exit(void)
{
	CP_Font_Free(myFont); // free font from memory
	CP_Sound_Free(goofyahh);
}

void print_Button(int posX, int posY, int sizeX, int sizeY, char const *text) {
	//buttonA
	if (IsAreaClicked(posX, posY, sizeX, sizeY, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
		//if hovered over, change sprite
		CP_Settings_Fill(CP_Color_Create(50, 255, 50, 255));
	} else CP_Settings_Fill(CP_Color_Create(255, 50, 50, 255)); //else default sprite

	CP_Graphics_DrawRect(posX, posY, sizeX, sizeY); // draws button rectangle
	CP_Settings_NoFill();

	CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));// prints text
	CP_Font_DrawText(text, posX, posY + 20); // <text here>
	CP_Settings_NoFill();
}


//add your init, update, exit to the corresponding button
void triggerMenu(void) {
	if (IsAreaClicked(buttonA.x, buttonA.y, 400, 100, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
		CP_Engine_SetNextGameState(lose_Init, lose_Update, lose_Exit); // loads keylock.c
	}
	else if (IsAreaClicked(buttonB.x, buttonB.y, 400, 100, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
		CP_Engine_SetNextGameState(test_util_Init, test_util_Update, test_util_Exit); // loads Flip Screen
	}
	else if (IsAreaClicked(buttonC.x, buttonC.y, 400, 100, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
		CP_Engine_SetNextGameState(credits_Init, credits_Update, credits_Exit); // loads <insert name here>
	}
	else if (IsAreaClicked(buttonD.x, buttonD.y, 400, 100, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
		CP_Engine_SetNextGameState(debug_Menu_Init, debug_Menu_Update, debug_Exit); // loads <insert name here>
	}
	else if (IsAreaClicked(buttonE.x, buttonE.y, 400, 100, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
		CP_Engine_SetNextGameState(debug_Menu_Init, debug_Menu_Update, debug_Exit); // loads <insert name here>
	}
	else if (IsAreaClicked(buttonF.x, buttonF.y, 400, 100, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
		CP_Engine_SetNextGameState(debug_Menu_Init, debug_Menu_Update, debug_Exit); // loads <insert name here>
	}
	else if (IsAreaClicked(buttonG.x, buttonG.y, 400, 100, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
		CP_Engine_SetNextGameState(debug_Menu_Init, debug_Menu_Update, debug_Exit); // loads <insert name here>
	}
	else if (IsAreaClicked(buttonH.x, buttonH.y, 400, 100, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
		CP_Engine_SetNextGameState(debug_Menu_Init, debug_Menu_Update, debug_Exit); // loads <insert name here>
	}
	else if (IsAreaClicked(buttonI.x, buttonI.y, 400, 100, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
		CP_Engine_SetNextGameState(debug_Menu_Init, debug_Menu_Update, debug_Exit); // loads <insert name here>
	}
	else if (IsAreaClicked(buttonJ.x, buttonJ.y, 400, 100, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
		CP_Engine_SetNextGameState(debug_Menu_Init, debug_Menu_Update, debug_Exit); // loads <insert name here>
	}
	else if (IsAreaClicked(buttonK.x, buttonK.y, 400, 100, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
		CP_Engine_SetNextGameState(debug_Menu_Init, debug_Menu_Update, debug_Exit); // loads <insert name here>
	}
	else if (IsAreaClicked(buttonL.x, buttonL.y, 400, 100, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
		CP_Engine_SetNextGameState(debug_Menu_Init, debug_Menu_Update, debug_Exit); // loads <insert name here>
	}
	else if (IsAreaClicked(buttonM.x, buttonM.y, 400, 100, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
		CP_Engine_SetNextGameState(debug_Menu_Init, debug_Menu_Update, debug_Exit); // loads <insert name here>
	}
	else if (IsAreaClicked(buttonN.x, buttonN.y, 400, 100, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
		CP_Engine_SetNextGameState(debug_Menu_Init, debug_Menu_Update, debug_Exit); // loads <insert name here>
	}
	else if (IsAreaClicked(buttonO.x, buttonO.y, 400, 100, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) {
		CP_Engine_SetNextGameState(debug_Menu_Init, debug_Menu_Update, debug_Exit); // loads <insert name here>
	}
	else if (IsAreaClicked(button3.x, button3.y, 250, 850, CP_Input_GetMouseX(), CP_Input_GetMouseY()) == 1) { 
		CP_Engine_SetNextGameState(New_Main_Menu_Init, New_Main_Menu_Update, New_Main_Menu_Exit); // loads newmainmenu.c
	}
}

