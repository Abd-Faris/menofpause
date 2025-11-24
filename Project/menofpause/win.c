#pragma once
// -----------------------------Gloomy's Escape----------------------------- //
// File:	win.c
// Authors:	[Men of Pause]
// Brief:	Gamestate for when the player wins
// 
// ------------------------------------------------------------------------- //

// ------INCLUDE FILES------------------------------------------------------ //

#include "cprocessing.h"
#include <stdio.h>
#include "levels.h"
#include "newmainmenu.h"
#include "Levels_Var.h"
// Global Variables
extern int die, inttime, min;
CP_Vector text;
CP_Sound winSFX = NULL;
CP_Font myFont;
float fader;
extern CP_Sound bgmusic;
CP_Image winbg, winbut, gloomyhappy, gloomyhappy2;
float gloomy_x, gloomy_y, yvelocity, gravity = 0.2f, jumpheight = -7.0f, ground_y = 200.0f;
double land = 0.0, pause = 1000.0;
int whenpaused = 0;

void win_Init(void) {
    //Loads assets
    winbg = CP_Image_Load("Assets/graphics/losebg.png");
    winbut = CP_Image_Load("Assets/graphics/winhud.png");
    gloomyhappy = CP_Image_Load("Assets/graphics/gloomyhappy.png");
    gloomyhappy2 = CP_Image_Load("Assets/graphics/gloomyhappy2.png");

    // cuts bg music
    CP_Sound_Free(bgmusic);

    //music assets
    winSFX = CP_Sound_Load("Assets/music/win.wav");
    CP_Sound_Play(winSFX);
    //loads font
    myFont = CP_Font_Load("Assets/Exo2-Regular.ttf");
    CP_Graphics_ClearBackground(CP_Color_Create(20, 20, 20, 255));
    fader = 255.0f;
    //sets gloomy position
    gloomy_x = 500.0f;
    gloomy_y = ground_y;
}

void win_Update(void) {

    //CP Settings
    CP_Settings_ImageMode(CP_POSITION_CORNER);
    CP_Image_Draw(winbg, 0.f, 0.f, (float)CP_Image_GetWidth(winbg), (float)CP_Image_GetHeight(winbg), 255);
    CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER, CP_TEXT_ALIGN_V_BASELINE);
    text = CP_Vector_Set(CP_System_GetWindowWidth() / 2.0f, CP_System_GetWindowHeight() / 2.0f);
    CP_Settings_TextSize(CP_System_GetWindowWidth() / 20.0f);
    CP_Settings_Fill(CP_Color_Create(3, 35, 0, 255));

    //draw asset
    CP_Image_Draw(winbut, -100, 300, 2000, 400, 255);

    //display statistics
    char lose[100] = { 0 };
    sprintf_s(lose, 100, "You Win! Deaths: %2d Time Taken: %02d:%02d", die, min, inttime);
    CP_Font_DrawText(lose, text.x, text.y);
    //fade in effect
    fader -= 2.0f;
    if (fader <= 0.0f) {
        fader = 0.0f;
    }

    //bottom text
    if (whenpaused == 0) { //the jump itself

        yvelocity += gravity;
        gloomy_y += yvelocity;

        //once gloomy hits the button stop the movement
        if (gloomy_y >= ground_y) {
            gloomy_y = ground_y;
            yvelocity = 0.0f;
            whenpaused = 1; //change to pause state
            land = CP_System_GetSeconds() * 1000.0;
        }
    } else {
        //pause state for 1 second
            double current_time = CP_System_GetSeconds() * 1000.0;
            if (current_time - land >= pause) { 
                yvelocity = jumpheight;
                whenpaused = 0;
            }
        }

    //gets difficulty
    int diff = game_difficulty();
    
    if (diff < 3) {
        CP_Image_Draw(gloomyhappy, gloomy_x, gloomy_y, 100, 100, 255); //draw gloomy
    }
    else if (diff == 3) {
        CP_Image_Draw(gloomyhappy2, gloomy_x, gloomy_y - 50.f, 100, 150, 255); //draw gloomy
    }

    //bottom text
    CP_Settings_TextSize(65.0f);
    CP_Font_DrawText("click anywhere to go back to main menu", 800, 600);

    //fade in effect
    if (fader > 0.0f) {
        CP_Settings_RectMode(CP_POSITION_CORNER);
        CP_Settings_Fill(CP_Color_Create(0, 255, 50, ((int)fader)));
        CP_Graphics_DrawRect(0.0f, 0.0f, (float)CP_System_GetWindowWidth(), (float)CP_System_GetWindowHeight());

    }

    if (CP_Input_MouseClicked() == 1) {
        CP_Engine_SetNextGameState(New_Main_Menu_Init, New_Main_Menu_Update, New_Main_Menu_Exit);
    }
}

void win_Exit(void) {
    //resets death count and timer
    die = 0;
    reset_game();
    CP_Image_Free(gloomyhappy);
}