#include "cprocessing.h"
#include "mainmenu.h"
#include "utils.h"
#include "keylock.h"
#include "control.h"
#include "debugmenu.h"
#include <math.h>

// ------------------ Utility ------------------
float clamp(float value, float min, float max) {
    if (value < min) return min;
    if (value > max) return max;
    return value;
}

// Circle-Rectangle Collision
int collision(float playerx, float playery, float radiusplayer,
    float rectX, float rectY, float rectW, float rectH)
{
    float closestX = clamp(playerx, rectX - rectW / 2, rectX + rectW / 2);
    float closestY = clamp(playery, rectY - rectH / 2, rectY + rectH / 2);

    float distanceX = playerx - closestX;
    float distanceY = playery - closestY;
    float distanceSquared = distanceX * distanceX + distanceY * distanceY;

    return distanceSquared < (radiusplayer * radiusplayer);
}

// ------------------ Globals ------------------
float playerX, playerY;
float playerRadius = 25.0f;
float playerStartX = 400.0f;
float playerStartY = 450.0f;
float playerStartW = 100.0f;
float playerStartH = 100.0f;

float keyX = 750.0f;
float keyY = 350.0f;
float keyoriX = 750.0f;
float keyoriY = 350.0f;
int keyCollected = 0;
int keydisplaced = 0;

float dropX = 1200.0f;   // drop zone rectangle position
float dropY = 450.0f;
float dropW = 100.0f;
float dropH = 100.0f;

float checkpointX = 900.0f; //check point dimensions
float checkpointY = 450.0f;
float checkpointW = 100.0f;
float checkpointH = 100.0f;

float enemyX = 400.0f; //check point dimensions
float enemyY = 300.0f;
float enemyW = 50.0f;
float enemyH = 50.0f;

int gameDone = 0; // everything disappears flag
int checkpointReach = 0; // checkpoint

// ------------------ Game State Functions ------------------
void Key_Init(void) {
    playerX = 400;
    playerY = 450;
    keyX = 750;
    keyY = 350;
    keyCollected = 0;
    gameDone = 0;
    checkpointReach = 0;
}

void Key_Update(void) {
    float dt = CP_System_GetDt();
    CP_Graphics_ClearBackground(CP_Color_Create(150, 150, 150, 255));

    // Stop everything if game is done
    if (gameDone) {
        CP_Engine_SetNextGameState(debug_Menu_Init, debug_Menu_Update, debug_Exit); // go to game state
        return;
    }
    // Return to debug menu if Q is pressed
    if (CP_Input_KeyDown(KEY_Q)) CP_Engine_SetNextGameState(debug_Menu_Init, debug_Menu_Update, debug_Exit); // go to game state

    // --- Player Movement ---
    movePlayer(&playerX, &playerY);
    /*
    if (CP_Input_KeyDown(KEY_D)) playerX += 500 * dt;
    if (CP_Input_KeyDown(KEY_A)) playerX -= 500 * dt;
    if (CP_Input_KeyDown(KEY_S)) playerY += 500 * dt;
    if (CP_Input_KeyDown(KEY_W)) playerY -= 500 * dt;
    */

    // --- Collision with Key ---
    if (!keyCollected && collision(playerX, playerY, playerRadius, keyX, keyY, 50, 50)) {
        keyCollected = 1; // pick up key
        keydisplaced = 0;
    }

    // --- Collision with Drop Zone ---
    if ((keyCollected) && collision(playerX, playerY, playerRadius, dropX, dropY, dropW, dropH)) {
        keyCollected = 0;  // drop the key
        gameDone = 1;      // trigger "everything disappears"
    }

    // --- Update Key Position if Collected ---
    if (keyCollected) {
        keyX = playerX;
        keyY = playerY - 80.0f; // stick above circle
    }
    if (collision(playerX, playerY, playerRadius, checkpointX, checkpointY, checkpointW, checkpointH) && keyCollected) {
        checkpointReach = 1;
    }
    
    if (keyCollected && collision(playerX, playerY, playerRadius, enemyX, enemyY, enemyW, enemyH)&& checkpointReach) {
        playerX = checkpointX;
        playerY = checkpointY;
        
    }
    if (!checkpointReach && keyCollected && collision(playerX, playerY, playerRadius, enemyX, enemyY, enemyW, enemyH)) {
        keydisplaced = 1;
        keyCollected = 0;
    }
    if (keydisplaced) {
        keyCollected = 0;
       keyX = keyoriX;
       keyY = keyoriY;
    }
    if (!keyCollected && collision(playerX, playerY, playerRadius, keyX, keyY, 50, 50)&& keydisplaced) {
        keyCollected = 1; // pick up key
        keydisplaced = 0;
    }
    

   

    // --- Draw Drop Zone ---
    CP_Settings_Fill(CP_Color_Create(0, 200, 200, 255)); // cyan drop zone
    CP_Graphics_DrawRect(dropX, dropY, dropW, dropH);

    CP_Settings_Fill(CP_Color_Create(0, 200, 200, 255)); // cyan drop zone
    CP_Graphics_DrawRect(playerStartX, playerStartY, playerStartW, playerStartH);
    
    // --- Draw Check Point ---
    CP_Settings_Fill(CP_Color_Create(0, 0, 200, 255)); // blue drop zone
    CP_Graphics_DrawRect(checkpointX, checkpointY, checkpointW, checkpointH);

    // --- Draw Check Point ---
    CP_Settings_Fill(CP_Color_Create(255, 0, 0, 255)); // red enemy
    CP_Graphics_DrawRect(enemyX, enemyY, enemyW, enemyH);
    // --- Draw Player ---
    CP_Settings_Fill(CP_Color_Create(100, 0, 255, 255));
    CP_Graphics_DrawCircle(playerX, playerY, playerRadius * 2);
    // --- Draw Key ---
    CP_Settings_RectMode(CP_POSITION_CENTER);
    CP_Settings_Fill(CP_Color_Create(255, 255, 0, 255)); // always yellow
    CP_Graphics_DrawRect(keyX, keyY, 50.0f, 50.0f);
}

void Key_Exit(void) {}
