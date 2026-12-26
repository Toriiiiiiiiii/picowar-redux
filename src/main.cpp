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
