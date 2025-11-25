// -----------------------------Gloomy's Escape----------------------------- //
// File:	giveup.c
// Authors:	[Men of Pause]
// Brief:	Lose gamestate for when the player gives up
// 
// ------------------------------------------------------------------------- //

// ------INCLUDE FILES------------------------------------------------------ //

#include "cprocessing.h"
#include <stdio.h>
#include "levels.h"
#include "newmainmenu.h"
#include "control.h"
#include "Levels_Var.h"
// Global Variables
extern int die, inttime, min;
CP_Vector text;
CP_Font myFont;
float fades;
CP_Sound loserSFX = NULL;
extern CP_Sound bgmusic;
CP_Image losebg, losebut, gloomyidle, gloomydead, enemyleft, enemyright;
extern float gloomy_w, gloomy_h, gloomy_x, gloomy_y, gloomyspeed, gloomyrotate;
extern float enemy_w, enemy_h, enemy_x, enemy_y, enemyspeed;
extern int collided, gloomydeath;

void reset2() {
    //resets animation
    enemy_x = -150.0f;
    gloomy_x = 600.0f;
    enemyspeed = 14.0f;
    gloomyspeed = 5.0f;
    collided = 0;
    gloomydeath = 0;
    gloomyrotate = 0;
}

void giveup_Init(void) {
    //load assets
    losebg = CP_Image_Load("Assets/graphics/losebg.png");
    losebut = CP_Image_Load("Assets/graphics/losehud.png");
    gloomyidle = CP_Image_Load("Assets/graphics/player right.png");
    gloomydead = CP_Image_Load("Assets/graphics/playerdeath.png");
    enemyleft = CP_Image_Load("Assets/graphics/enemy left.png");
    enemyright = CP_Image_Load("Assets/graphics/enemy right.png");
    //reset function to reset animation for lose screen
    reset2();

    // cuts bg music
    CP_Sound_Free(bgmusic);
    //loads font
    myFont = CP_Font_Load("Assets/Exo2-Regular.ttf");
    CP_Graphics_ClearBackground(CP_Color_Create(20, 20, 20, 255));
    //inits fade value
    fades = 255.0f;
    //music assets
    loserSFX = CP_Sound_Load("Assets/music/lose.wav");
    CP_Sound_Play(loserSFX);
}

void giveup_Update(void) {
    //CP Settings
    CP_Settings_ImageMode(CP_POSITION_CORNER);
    CP_Image_Draw(losebg, 0.f, 0.f, (float)CP_Image_GetWidth(losebg), (float)CP_Image_GetHeight(losebg), 255);
    CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER, CP_TEXT_ALIGN_V_BASELINE);
    text = CP_Vector_Set(CP_System_GetWindowWidth() / 2.0f, CP_System_GetWindowHeight() / 2.0f);
    CP_Settings_TextSize(CP_System_GetWindowWidth() / 20.0f);
    CP_Settings_Fill(CP_Color_Create(255, 0, 0, 255));
    
    //draw asset
    CP_Image_Draw(losebut, -100, 300, 2000, 400, 255);

    //display statistics
    char lose[100] = { 0 };
    sprintf_s(lose, 100, "You Gave Up! Time Taken: %02d:%02d",min, inttime);
    CP_Font_DrawText(lose, text.x, text.y);
    //fade in effect
    fades -= 2.0f;
    if (fades <= 0.0f) {
        fades = 0.0f;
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
    //if left click, go to main menu
    if (CP_Input_MouseClicked() == 1) {
        CP_Engine_SetNextGameState(Level_Menu_Init, Level_Menu_Update, Level_Menu_Exit);
    }

    //fade in effect
    if (fades > 0.0f) {
        CP_Settings_RectMode(CP_POSITION_CORNER);
        CP_Settings_Fill(CP_Color_Create(255, 50, 50, ((int)fades)));
        CP_Graphics_DrawRect(0.0f, 0.0f, (float)CP_System_GetWindowWidth(), (float)CP_System_GetWindowHeight());

    }
}

void giveup_Exit(void) {
    //resets death count and timer
    die = 0;
    inttime = 0;
    CP_Sound_StopAll();
    reset_game();

}