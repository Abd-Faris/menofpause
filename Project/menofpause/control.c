#include "cprocessing.h"

void player(CP_Vector *player1) { // use a CP_Vector thx

	CP_Settings_Fill(CP_Color_Create(100, 0, 255, 255));
	CP_Graphics_DrawCircle(player1->x, player1->y, 150); // draws circle on coords given
	CP_Settings_NoFill;



	float dt = CP_System_GetDt(); // finds deltatime

	if (CP_Input_KeyTriggered(KEY_D) || CP_Input_KeyDown(KEY_D)) { // moves left when d pressed or held
		if (player1->x <= CP_System_GetWindowWidth()) {
			player1->x += 500 * dt;
		}
	}
	if (CP_Input_KeyTriggered(KEY_A) || CP_Input_KeyDown(KEY_A)) { // moves right when a pressed or held
		if (player1->x > 0) {
			player1->x -= 500 * dt;
		}
	}

	if (CP_Input_KeyTriggered(KEY_S) || CP_Input_KeyDown(KEY_S)) { // moves down when s pressed or held
		if (player1->y <= CP_System_GetWindowHeight()) {
			player1->y += 500 * dt;

		}
	}

	if (CP_Input_KeyTriggered(KEY_W) || CP_Input_KeyDown(KEY_W)) { // moves up when w pressed or held
		if (player1->y > 0) {
			player1->y -= 500 * dt;

		}
	}
}