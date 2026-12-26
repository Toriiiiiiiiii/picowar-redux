#include "Game.h"

#include <cstdio>
#include <cstring>

#include <raylib.h>

#include "UIMainMenu.h"

#ifdef WIN32
	#include <io.h>
	#define F_OK 0
	#define access _access
#else
	#include <unistd.h>
#endif // WIN32

GameSettings Game::settings = {0};
GameState Game::state = GameState::Menu;

bool Game::hasSettings() {
	if(access("settings.txt", F_OK) == 0) return true;
	return false;
}


void Game::loadSettings() {
	if(Game::hasSettings()) {
		FILE *file = fopen("settings.txt", "r");
		if(!file) return;

		char opt[256] = {0};
		int val = 0;

		while(fscanf(file, "%s %d\n", opt, &val) != EOF) {
			if(!strcmp(opt, "fullscreen")) Game::settings.fullscreen = val;
			else if(!strcmp(opt, "resolutionX")) Game::settings.resolutionX = val;
			else if(!strcmp(opt, "resolutionY")) Game::settings.resolutionY = val;
		}

		fclose(file);
	} else {
		Game::settings.fullscreen = true;
		Game::settings.resolutionX = GetScreenWidth();
		Game::settings.resolutionY = GetScreenHeight();

		printf("%d %d\n", GetScreenWidth(), GetScreenHeight());

		Game::saveSettings();
	}
}


void Game::saveSettings() {
	FILE *file = fopen("settings.txt", "w");
	if(!file) return;

	fprintf(file, "fullscreen %d\n", (int)Game::settings.fullscreen);
	fprintf(file, "resolutionX %d\n", (int)Game::settings.resolutionX);
	fprintf(file, "resolutionY %d\n", (int)Game::settings.resolutionY);
}

GameSettings *Game::getSettings() { return &settings; }

GameState Game::getState() { return state; }
void Game::setState(GameState s) { state = s; }


void Game::Init() {
	if(ui) delete ui;

	switch(Game::getState()) {
		case GameState::Menu:
			ui = new UIMainMenu();
			break;
		default:
			ui = new UIRoot();
			break;
	}

	ui->Init();
	prevState = Game::state;
}

void Game::Update() {
	// Handle game states
	if(prevState != Game::state) Init();
	ui->Update();
}

void Game::Render() {
	ui->Render();

	if(Game::getState() == GameState::Battle) battleMap.Render();
}
