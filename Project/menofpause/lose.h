#pragma once
// -----------------------------Gloomy's Escape----------------------------- //
// File:	lose.h
// Authors:	[Men of Pause]
// Brief:	This file contains the declarations of the win/lose gamestates
// 
// ------------------------------------------------------------------------- //
//
// 
// ------------------------------------------------------------------------- //
// File:	lose.c
// Brief:	Gamestate for when the player runs out of time or lives
//
void lose_Init(void);
void lose_Update(void);
void lose_Exit(void);
//
// ------------------------------------------------------------------------- //
// File:	win.c
// Brief:	Gamestate for when the player wins
//
void win_Init(void);
void win_Update(void);
void win_Exit(void);
//
// ------------------------------------------------------------------------- //
// File:	giveup.c
// Brief:	Gamestate for when the player wins
//
void giveup_Init(void);
void giveup_Update(void);
void giveup_Exit(void);