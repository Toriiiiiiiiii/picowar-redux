#pragma once
#include <vector>
#include <cstdio>
#include <raylib.h>

typedef void UIClickEvent;
#define UIClickArgs Vector2 clickPosition


class UIElement {
	public:
		UIElement *parent;
		std::vector<UIElement*> children;

		Vector2 position;
		Vector2 size;

		UIElement(Vector2 pos, Vector2 size) : position(pos), size(size) { }
		virtual UIClickEvent onClick(UIClickArgs) {}

		virtual void Init() {
			for(auto& child : children) child->Init();
		}

		virtual void Update() {
			if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
				Vector2 clickPos = GetMousePosition();
				clickPos.x -= position.x;
				clickPos.y -= position.y;

				if(clickPos.x >= 0 && clickPos.x < size.x && clickPos.y >= 0 && clickPos.y < size.y)
					onClick(clickPos);
			}

			for(auto& child : children) child->Update();
		}

		virtual void Render() {
			for(auto& child : children) child->Render();
		}
};


class UIRoot : public UIElement {
	public:
		UIRoot() : UIElement((Vector2){0, 0}, (Vector2){0, 0}) { }
		UIClickEvent onClick(UIClickArgs) { }
};


class UIButton : public UIElement {
	public:
		char *text = (char *)"Button";
		Color bg = RAYWHITE;
		Color hover = LIGHTGRAY;
		Color click = GRAY;

		Color outline = LIGHTGRAY;
		Color textCol = BLACK;

		UIButton(Vector2 pos, Vector2 size) : UIElement(pos, size) { }

		void Render() {
			Vector2 clickPos = GetMousePosition();
			clickPos.x -= position.x;
			clickPos.y -= position.y;

			if(clickPos.x >= 0 && clickPos.x < size.x && clickPos.y >= 0 && clickPos.y < size.y)
				if(IsMouseButtonDown(MOUSE_BUTTON_LEFT))
					DrawRectangle(
						(int)position.x, (int)position.y,
						(int)size.x, (int)size.y,
						click
					);
				else
					DrawRectangle(
						(int)position.x, (int)position.y,
						(int)size.x, (int)size.y,
						hover
					);
			else
				DrawRectangle(
					(int)position.x, (int)position.y,
					(int)size.x, (int)size.y,
					bg
				);

			DrawRectangleLines(
				(int)position.x, (int)position.y,
				(int)size.x, (int)size.y,
				outline
			);

			int offset = MeasureText(text, 20) / 2;
			DrawText(text, (int)position.x + offset, (int)position.y + ((int)size.y / 2 - 10), 20, textCol);

			UIElement::Render();
		}
};
