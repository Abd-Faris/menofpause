#include "cprocessing.h"
#include "mainmenu.h"
#include "utils.h"
#include "keylock.h"
#include "control.h"
#include "debugmenu.h"
#include <math.h>

// ------------------ Structs ------------------

struct checkpoint {
    float x;
    float y;
    float w;
    float h;
    float posx;
    float posy;
};

// Use the correct struct type for each array
#define numcp 4
struct checkpoint c[numcp] = {
    {800.0f, 450.0f, 100.0f, 100.0f},
    {1000.0f, 450.0f, 100.0f, 100.0f},
    {1200.0f, 600.0f, 100.0f, 100.0f},
    {1400.0f, 600.0f, 100.0f, 100.0f}
};

#define keys 1
struct checkpoint k[keys] = {
    {600.0f, 300.0f, 50.0f, 50.0f}
};

#define enemies 1
struct checkpoint e[enemies] = {
    {100.0f, 300.0f, 50.0f, 50.0f}
};

#define portals 4
struct checkpoint p[portals] = {
    {500.0f, 300.0f, 100.0f, 100.0f},
    {500.0f, 500.0f, 100.0f, 100.0f},
    {500.0f, 700.0f, 100.0f, 100.0f},
    {100.0f, 800.0f, 100.0f, 100.0f}
};


// ------------------ Collision ------------------

int collision1(float playerx, float playery, float playerw, float playerh, struct checkpoint cp) {
    float leftplay = playerx - playerw / 2;
    float rightplay = playerx + playerw / 2;
    float topplay = playery - playerh / 2;
    float bottomplay = playery + playerh / 2;

    float cpleft = cp.x - cp.w / 2;
    float cpright = cp.x + cp.w / 2;
    float cptop = cp.y - cp.h / 2;
    float cpbottom = cp.y + cp.h / 2;

   
    if (leftplay > cpright || rightplay < cpleft || topplay > cpbottom || bottomplay < cptop) {
        return 0;
    }
    else {
        return 1;
    }
}

// ------------------ Drawing ------------------

void CPdrawrec(struct checkpoint cp) {
     // blue rectangle
    CP_Graphics_DrawRect(cp.x, cp.y, cp.w, cp.h);      
}

// ------------------ Globals ------------------

float playerX, playerY, playerW, playerH;
float playerStartX = 50.0f;
float playerStartY = 450.0f;
float playerStartW = 100.0f;
float playerStartH = 100.0f;

float keyX = 750.0f;
float keyY = 350.0f;
float keyoriX = 750.0f;
float keyoriY = 350.0f;
int keyCollected = 0;
int keydisplaced = 0;
int teleported = 0;
float btwtele = 0;


int gameDone = 0;
int lastCheckpoint = -1; //stores which checkpoint was last reached

// ------------------ Game State Functions ------------------

void Key_Init(void) {
    playerX = playerStartX;
    playerY = playerStartY;
    playerW = playerStartW;
    playerH = playerStartH;

    keyX = keyoriX;
    keyY = keyoriY;

    keyCollected = 0;
    keydisplaced = 0;
    gameDone = 0;
    lastCheckpoint = -1;
}

void Key_Update(void) {
    float dt = CP_System_GetDt();
    CP_Graphics_ClearBackground(CP_Color_Create(150, 150, 150, 255));

    // Quit
    if (CP_Input_KeyDown(KEY_Q)) {
        CP_Engine_SetNextGameState(debug_Menu_Init, debug_Menu_Update, debug_Exit);
        return;
    }

    // Stop if done
    if (gameDone) {
        CP_Engine_SetNextGameState(debug_Menu_Init, debug_Menu_Update, debug_Exit);
        return;
    }

    // --- Player Movement ---
    movePlayer(&playerX, &playerY);

    // --- Collision with Key ---
    if (!keyCollected && collision1(playerX, playerY, playerW, playerH, k[0])) {
        keyCollected = 1;
        keydisplaced = 0;
    }

    // --- Collision with Drop Zone (last checkpoint) ---
    if (keyCollected && collision1(playerX, playerY, playerW, playerH, c[numcp - 1])) {
        keyCollected = 0;
        gameDone = 1; // trigger win state
    }

    // --- Update Key Position ---
    if (keyCollected) {
        keyX = playerX;
        keyY = playerY - 80.0f; // follow player
    }

    // --- Checkpoint + Enemy Collision Logic ---
    for (int i = 0; i < numcp; i++) {
        if (collision1(playerX, playerY, playerW, playerH, c[i])) {

            // --- If player reached the LAST checkpoint ---
            if (i == numcp - 1) {
                if (!keyCollected) {
                    // No key → die and respawn
                    if (lastCheckpoint != -1) {
                        playerX = c[lastCheckpoint].x;
                        playerY = c[lastCheckpoint].y;
                    }
                    else {
                        // If no checkpoint reached yet, respawn at start
                        playerX = playerStartX;
                        playerY = playerStartY;
                    }
                }
                else {
                    // Has key → win game
                    keyCollected = 0;
                    gameDone = 1;
                }
            }

            // --- For all other  checkpoints ---
            else {
                lastCheckpoint = i; // save last checkpoint only for normal ones
            }
        }
    }





    //Enemy collision resets to last checkpoint
    for (int i = 0; i < enemies; i++) {
        if (collision1(playerX, playerY, playerW, playerH, e[i])) {
            keydisplaced = 1;
            keyCollected = 0;

            if (lastCheckpoint != -1) {
                playerX = c[lastCheckpoint].x;
                playerY = c[lastCheckpoint].y;
            }
            else {
                // If no checkpoint reached yet
                playerX = playerStartX;
                playerY = playerStartY;
            }
        }
    }
    if (btwtele > 0) {
        btwtele -= CP_System_GetDt();
    }

   

        // Teleport player if touching a portal and not on cooldown
    for (int i = 0; i < portals; i++) {
        if (!teleported && btwtele <= 0 && collision1(playerX, playerY, playerW, playerH, p[i])) {
            if (i % 2 == 0 && i + 1 < portals) {
                // even → teleport to next
                playerX = p[i + 1].x;
                playerY = p[i + 1].y;
            }
            else if (i % 2 == 1) {
                // odd → teleport to previous
                playerX = p[i - 1].x;
                playerY = p[i - 1].y;
            }

            teleported = 1;
            btwtele = 5.0f;
            break; // prevent multiple teleports
        }
    }

    // Reset teleport once player leaves all portals
    int inPortal = 0;
    for (int i = 0; i < portals; i++) {
        if (collision1(playerX, playerY, playerW, playerH, p[i])) {
            inPortal = 1;
            break;
        }
    }
    if (!inPortal) teleported = 0;

    // ------------------ DRAWING ------------------

    // Checkpoints
    for (int i = 0; i < numcp; i++) {
        CP_Settings_Fill(CP_Color_Create(0, 0, 200, 255));
        CPdrawrec(c[i]);
    }


    // Portals
    for (int i = 0; i < portals; i++) {
        CP_Settings_Fill(CP_Color_Create(0, 100, 100, 255));
        CPdrawrec(p[i]);
    }

    // Enemies
    CP_Settings_Fill(CP_Color_Create(255, 0, 0, 255)); // red
    for (int i = 0; i < enemies; i++) CP_Graphics_DrawRect(e[i].x, e[i].y, e[i].w, e[i].h);

    // Keys
    CP_Settings_Fill(CP_Color_Create(255, 255, 0, 255)); // yellow
    if (keyCollected) {
        CP_Graphics_DrawRect(keyX, keyY, k[0].w, k[0].h);
    }
    else {
        for (int i = 0; i < keys; i++) {
            CP_Graphics_DrawRect(k[i].x, k[i].y, k[i].w, k[i].h);
        }
    }

    // Player
    CP_Settings_Fill(CP_Color_Create(0, 200, 200, 255)); // cyan
    CP_Graphics_DrawRect(playerX, playerY, playerW, playerH);
}




void Key_Exit(void) {}
