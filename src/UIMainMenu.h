#pragma once
#include "UIElement.h"
#include "Game.h"

#include <cstdio>

class MainMenu_Play : public UIButton {
	public:
		MainMenu_Play(Vector2 pos, Vector2 size) : UIButton(pos, size) { }

		void Init() {
			text = (char*)"Play";
			UIButton::Init();
		}

		UIClickEvent onClick(UIClickArgs) {
			Game::setState(GameState::Battle);
			printf("Clicked play\n");
		}
};

class UIMainMenu : public UIRoot {
	public:
		UIMainMenu() : UIRoot() { }

		void Init() {
			children.push_back(new MainMenu_Play((Vector2){100, 100}, (Vector2){256, 50}));
			UIRoot::Init();
		}
};
