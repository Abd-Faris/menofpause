//---------------------------------------------------------
// file:	main.c
// author:	[Men of Pause]
//
// brief:	Main entry point for the sample project
//			of the CProcessing library
//
// Copyright © 2020 DigiPen, All rights reserved.
//---------------------------------------------------------

#include "cprocessing.h"
#include "mainmenu.h"
#include "newmainmenu.h"
#include "Levels.h"
#include "logo.h"
#include "keylock.h"


// main() the starting point for the program
// CP_Engine_SetNextGameState() tells CProcessing which functions to use for init, update and exit
// CP_Engine_Run() is the core function that starts the simulation
int main(void)
{
	//CP_Engine_SetNextGameState(logo_init, logo_update, logo_exit);
	CP_Engine_SetNextGameState(Level_editor_Init, Level_editor_Update, Level_editor_Exit);
	CP_System_SetWindowSize(1600, 900);
	CP_Engine_Run(0);
	return 0;
}
