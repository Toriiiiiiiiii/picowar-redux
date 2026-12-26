/* PICOWAR -- Real-Time Strategy Game in C++.
 * Copyright (C) Tori A. Hall, 2026-2027
 *
 * Started:      2026-12-24
 * Last Updated: 2026-12-26
 *
 * I do not consent to the code in this repository being used for
 * training AI models. This code remains free and open source,
 * and the software provides no warranty to the extent allowed by
 * the law.
 *
 * You are free to modify and create your own derivatives of this
 * project, however it must be non-commercial. Any and all derivative
 * work *must* credit me as the original author.
 *
 * All code, sound effects, and other assets for this project are not
 * generated using Generative AI Models. It is all human-made, and any
 * contributors *must* follow this. Any AI-Generated code or assets will
 * be removed from the repository.
 *
 * This project uses Raylib for graphics, sound and other utilities. I am
 * not the creator of, or a contributor to, Raylib. Any and all issues
 * regarding raylib should be reported to Raylib's Git repository at
 * https://github.com/raysan5/raylib.
 */

#include <raylib.h>

#include "Game.h"

int main(int argc, char **argv) {
	GameSettings *settings = Game::getSettings();
	Game::loadSettings();

	SetTraceLogLevel(LOG_ERROR);

	if(settings->fullscreen) SetConfigFlags(FLAG_FULLSCREEN_MODE);
	InitWindow(settings->resolutionX, settings->resolutionY, "Hello, World!");

	Game *game = new Game();
	game->Init();

	while(!WindowShouldClose()) {
		game->Update();

		BeginDrawing();
		ClearBackground(BLACK);

		game->Render();
		EndDrawing();
	}

	CloseWindow();
	delete game;
	return 0;
}
