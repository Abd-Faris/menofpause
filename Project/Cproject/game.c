#include "cprocessing.h"
#include "mainmenu.h"
#include "utils.h"

CP_Vector circle1Pos, circle2Pos, circle3Pos, healthrectback, healthrect;
int  health, sizebwrect;
float hpercent;

// function to generate small rectangle
void smallrect(int number) {
	CP_Settings_Fill(CP_Color_Create(255, 0, 0, 255));
	CP_Graphics_DrawRect(healthrectback.x + (number) * sizebwrect, CP_System_GetWindowHeight() / 5, 100, 25);
	CP_Settings_NoFill;
}

void Game_Init(void)
{
	circle1Pos = CP_Vector_Set(CP_System_GetWindowWidth() / 2.0f, CP_System_GetWindowHeight() / 2); // player circle vector
	circle2Pos = CP_Vector_Set(CP_System_GetWindowWidth() / 4.0f, CP_System_GetWindowHeight() / 2); // damage circle vector
	circle3Pos = CP_Vector_Set(CP_System_GetWindowWidth() / 1.333f, CP_System_GetWindowHeight() / 2); // health circle vector
	healthrectback = CP_Vector_Set(CP_System_GetWindowWidth() / 18.0f, CP_System_GetWindowHeight() / 15); // health rectangle vector
	CP_Settings_RectMode(CP_POSITION_CORNER); // makes rectangles draw from top left corner
	health = 1425; // health
	hpercent = 100.0; // percentage of health (100 at start)

}


void Game_Update(void)
{
	float dt = CP_System_GetDt(); // get delta time

	CP_Graphics_ClearBackground(CP_Color_Create(180, 180, 180, 255)); // make background grey

	CP_Settings_Fill(CP_Color_Create(255, 0, 0, 255)); // Damage Circle
	CP_Graphics_DrawCircle(circle2Pos.x, circle2Pos.y, 300);
	CP_Settings_NoFill;

	CP_Settings_Fill(CP_Color_Create(0, 255, 0, 255)); // Health Circle
	CP_Graphics_DrawCircle(circle3Pos.x, circle3Pos.y, 300);
	CP_Settings_NoFill;

	CP_Settings_Fill(CP_Color_Create(0, 0, 255, 255)); // Player
	CP_Graphics_DrawCircle(circle1Pos.x, circle1Pos.y, 100);
	CP_Settings_NoFill;

	CP_Settings_Fill(CP_Color_Create(100, 0, 0, 255));// health bar background
	CP_Graphics_DrawRect(healthrectback.x, healthrectback.y, health, 100);
	CP_Settings_NoFill;


	CP_Settings_Fill(CP_Color_Create(255, 0, 0, 255)); // health bar
	CP_Graphics_DrawRect(healthrectback.x, healthrectback.y, health*(hpercent/100), 100); // health is the width of the rectangle * percentage
	CP_Settings_NoFill;

	if (CP_Input_KeyTriggered(KEY_D) || CP_Input_KeyDown(KEY_D)) { // move right
		if (circle1Pos.x <= CP_System_GetWindowWidth()) {
			circle1Pos.x += 500 * dt;
		}
	}
	if (CP_Input_KeyTriggered(KEY_A) || CP_Input_KeyDown(KEY_A)) { // move left
		if (circle1Pos.x > 0) {
			circle1Pos.x -= 500 * dt;
		}
	}

	if (CP_Input_KeyTriggered(KEY_S) || CP_Input_KeyDown(KEY_S)) { // move down
		if (circle1Pos.y <= CP_System_GetWindowHeight()) {
			circle1Pos.y += 500 * dt;
		}
	}

	if (CP_Input_KeyTriggered(KEY_W) || CP_Input_KeyDown(KEY_W)) { // move up
		if (circle1Pos.y > 0) {
			circle1Pos.y -= 500 * dt;
		}
	}

	// when circles intersect

	int inDamage = AreCirclesIntersecting(circle1Pos.x, circle1Pos.y, 50, circle2Pos.x, circle2Pos.y, 150);
	int inHealth = AreCirclesIntersecting(circle1Pos.x, circle1Pos.y, 50, circle3Pos.x, circle3Pos.y, 150);

	if (inDamage == 1 && hpercent > 0 + dt) { // player and damage intersect, -5 health
		hpercent -= 25 * dt;
	}
	else if (inHealth == 1 && hpercent < 100) { // player and health intersect, +5 health
		hpercent += 25 * dt;
	}

	// hpercent {0, 100}

	hpercent = hpercent < 0 ? 0 : hpercent;
	hpercent = hpercent > 100 ? 100 : hpercent;

	// exit game to main menu by pressing "q"

	if (CP_Input_KeyTriggered(KEY_Q)) {
		CP_Engine_SetNextGameState(Main_Menu_Init, Main_Menu_Update, Main_Menu_Exit);
	}

	// space between each small rectangle

	sizebwrect = CP_System_GetWindowWidth() / 10.87f;

	if (hpercent >= 90) { // when more than 90% health, all 10 bars
		int i=0;
		do {
			smallrect(i);
			i++;
		} while (i < 10);
	}
	else if (hpercent >= 80) { // when more than 80% health, 9 bars
		int i = 0;
		do {
			smallrect(i);
			i++;
		} while (i < 9);
	}
	else if (hpercent >= 70) { // when more than 70% health, 8 bars
		int i = 0;
		do {
			smallrect(i);
			i++;
		} while (i < 8);
	}

	else if (hpercent >= 60) { // when more than 60% health, 7 bars
		int i = 0;
		do {
			smallrect(i);
			i++;
		} while (i < 7);
	}

	else if (hpercent >= 50) { // when more than 50% health, 6 bars
		int i = 0;
		do {
			smallrect(i);
			i++;
		} while (i < 6);
	}

	else if (hpercent >= 40) { // when more than 40% health, 5 bars
		int i = 0;
		do {
			smallrect(i);
			i++;
		} while (i < 5);
	}

	else if (hpercent >= 30) { // when more than 30% health, 4 bars
		int i = 0;
		do {
			smallrect(i);
			i++;
		} while (i < 4);
	}

	else if (hpercent >= 20) { // when more than 20% health, 3 bars
		int i = 0;
		do {
			smallrect(i);
			i++;
		} while (i < 3);
	}
	else if (hpercent >= 10) { // when more than 10% health, 2 bars
		int i = 0;
		do {
			smallrect(i);
			i++;
		} while (i < 2);
	}

	else if (hpercent > 0) { // when more than 0 health, 1 bar
	smallrect(0);
	}
}

void Game_Exit(void)
{

}