#pragma once
// -----------------------------Gloomy's Escape----------------------------- //
// File:	lose.c
// Authors:	[Men of Pause]
// Brief:	Gamestate for when the player runs out of time or lives
// 
// ------------------------------------------------------------------------- //

// ------INCLUDE FILES------------------------------------------------------ //

#include "cprocessing.h"
#include <stdio.h>
#include "levels.h"
#include "newmainmenu.h"
// Global Variables
extern int die, inttime, min;
CP_Vector text;
CP_Sound loseSFX = NULL;
CP_Font myFont;
float fade;
extern CP_Sound bgmusic;
extern diff, lives, minutes, seconds;
CP_Image losebg, losebut, gloomyidle, gloomydead, enemyleft, enemyright;
float gloomy_w = 100.0f, gloomy_h = 100.0f, gloomy_x = 800.0f, gloomy_y = 200.0f, gloomyspeed, gloomyrotate = 0;
float enemy_w = 100.0f, enemy_h = 100.0f, enemy_x, enemy_y = 200.0f, enemyspeed;
int collided = 0, gloomydeath = 0;

void reset() {
    //resets animation
    enemy_x = -150.0f;
    gloomy_x = 600.0f;
    enemyspeed = 14.0f;
    gloomyspeed = 5.0f;
    collided = 0;
    gloomydeath = 0;
    gloomyrotate = 0;
}

void lose_Init(void) {
    //Loads assets
    losebg = CP_Image_Load("Assets/graphics/losebg.png");
    losebut = CP_Image_Load("Assets/graphics/losehud.png");
    gloomyidle = CP_Image_Load("Assets/graphics/player right.png");
    gloomydead = CP_Image_Load("Assets/graphics/playerdeath.png");
    enemyleft = CP_Image_Load("Assets/graphics/enemy left.png");
    enemyright = CP_Image_Load("Assets/graphics/enemy right.png");
    //reset function to reset animation for lose screen
    reset();

    //cuts bg music
    CP_Sound_Free(bgmusic);
    //loads fonts
    myFont = CP_Font_Load("Assets/Exo2-Regular.ttf");
    CP_Graphics_ClearBackground(CP_Color_Create(20, 20, 20, 255));
    fade = 255.0f;

    //music assets
    loseSFX = CP_Sound_Load("Assets/music/lose.wav");
    CP_Sound_Play(loseSFX);
    
}

void lose_Update(void) {
    //CP Settings
    CP_Settings_ImageMode(CP_POSITION_CORNER);
    CP_Image_Draw(losebg, 0.f, 0.f, (float)CP_Image_GetWidth(losebg), (float)CP_Image_GetHeight(losebg), 255);
    CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER, CP_TEXT_ALIGN_V_BASELINE);
    text = CP_Vector_Set(CP_System_GetWindowWidth() / 2.0f, CP_System_GetWindowHeight() / 2.0f);
    CP_Settings_TextSize(CP_System_GetWindowWidth() / 20.0f);
    CP_Settings_Fill(CP_Color_Create(255, 0, 0, 255));

    //draw asset
    CP_Image_Draw(losebut, -100, 300, 2000, 400, 255);

    //displays statistics
    char lose[100] = { 0 };
    if (diff == 2 || diff == 3) {
        sprintf_s(lose, 100, "You Lost! Lives: %d Time Left: %02d:%02d", lives, minutes, seconds);
        CP_Font_DrawText(lose, text.x, text.y);
    }
    else {
        sprintf_s(lose, 100, "You Lost! Deaths: %d Time Taken: %02d:%02d", die, min, inttime);
        CP_Font_DrawText(lose, text.x, text.y);
    }
    //fade in effect
    fade -= 2.0f;
    if (fade <= 0.0f) {
        fade = 0.0f;
    }
    //gloomy and enemy interaction
    gloomy_x += gloomyspeed;
    enemy_x += enemyspeed;
    if (collided == 0) {
        int xcollided = (enemy_x + enemy_w >= gloomy_x) && (enemy_x <= gloomy_x + gloomy_w);
        if (xcollided) {
            collided = 1;
            gloomydeath = 1;
            enemy_x = gloomy_x - enemy_w;
            enemyspeed = -15.0f;
        }
    }

    //iteration when they collide
    if (collided == 1) {
        if (gloomyrotate < 90) {
            gloomyrotate += 15.0f;
        }
        CP_Image_Draw(enemyleft, enemy_x, enemy_y, enemy_w, enemy_h, 255);
            gloomyspeed *= 0.93f;
            if (gloomyspeed < 0.01f) {
                gloomyspeed = 0;
            }
    }
    else if (collided == 0) {
        CP_Image_Draw(enemyright, enemy_x, enemy_y, enemy_w, enemy_h, 255);
    }

    if (gloomydeath == 1) {
        CP_Image_DrawAdvanced(gloomydead, gloomy_x, gloomy_y, gloomy_w, gloomy_h, 255, gloomyrotate);
    }
    else if (gloomydeath == 0) {
        CP_Image_Draw(gloomyidle, gloomy_x, gloomy_y, gloomy_w, gloomy_h, 255);
    }

    //bottom text
    CP_Settings_TextSize(65.0f);
    CP_Font_DrawText("click anywhere to go back to level menu", 800, 600);
    if (CP_Input_MouseClicked() == 1) {
        CP_Engine_SetNextGameState(Level_Menu_Init, Level_Menu_Update, Level_Menu_Exit);
    }

    //fade in effect
    if (fade > 0.0f) {
        CP_Settings_RectMode(CP_POSITION_CORNER);
        CP_Settings_Fill(CP_Color_Create(255, 50, 50, ((int)fade)));
        CP_Graphics_DrawRect(0.0f, 0.0f, (float)CP_System_GetWindowWidth(), (float)CP_System_GetWindowHeight());
    }
}

void lose_Exit(void) {
    //resets death count and timer
    die = 0;
    inttime = 0;
    CP_Sound_StopAll();
    reset_game();
}