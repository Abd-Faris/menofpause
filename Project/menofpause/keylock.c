#include "cprocessing.h"
#include "mainmenu.h"
#include "utils.h"
#include "keylock.h"

#include <math.h>

// Clamp helper (you can also write your own if utils.h doesn’t have it)
float clamp(float value, float min, float max) {
    if (value < min) return min;
    if (value > max) return max;
    return value;
}

int collision(float playerx, float playery, float radiusplayer,
    float keyx, float keyy, float keywidth, float keyheight)
{
    // Find closest point to the circle within the rectangle
    float closestX = clamp(playerx, keyx - keywidth / 2, keyx + keywidth / 2);
    float closestY = clamp(playery, keyy - keyheight / 2, keyy + keyheight / 2);

    // Calculate distance between circle’s center and this closest point
    float distanceX = playerx - closestX;
    float distanceY = playery - closestY;
    float distanceSquared = distanceX * distanceX + distanceY * distanceY;

    // If distance is less than radius^2 → collision
    return distanceSquared < (radiusplayer * radiusplayer);
}


float keyX = 750.0f;
float keyY = 350.0f;

void Key_Init(void) {
    keyX = 750;
    keyY = 350;
}

void Key_Update(void) {
    CP_Graphics_ClearBackground(CP_Color_Create(150, 150, 150, 255));

    // Draw key
    CP_Settings_Fill(CP_Color_Create(255, 255, 0, 255));
    CP_Settings_RectMode(CP_POSITION_CENTER);
    CP_Graphics_DrawRect(keyX, keyY, 50.0f, 50.0f);

    if (collision == 1) {
        CP_Graphics_DrawRect(, keyY, 50.0f, 50.0f);
    }
}

void Key_Exit(void) {}