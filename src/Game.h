#pragma once

#include "UIElement.h"

enum class GameState {
	Menu,
	Battle,
	Victory,
	Defeat,
};

typedef struct {
	bool fullscreen;
	int resolutionX;
	int resolutionY;
} GameSettings;

class Game {
	private:
		static GameSettings settings;
		static GameState state;
	public:
		static GameSettings *getSettings();
		static bool hasSettings();
		static void loadSettings();
		static void saveSettings();

		static GameState getState();
		static void setState(GameState);

		Game() : ui() {}

		UIRoot *ui;
		GameState prevState;

		void Init();
		void Render();
		void Update();
};
