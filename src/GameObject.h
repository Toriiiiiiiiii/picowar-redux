#pragma once
#include <vector>
#include <raylib.h>

class GameObject {
	public:
		Vector2 position;
		float size;

		GameObject() : position((Vector2){0,0}), size(1) {}
		GameObject(Vector2 pos) : position(pos), size(1) {}
		GameObject(Vector2 pos, float s) : position(pos), size(s) {}

		GameObject *parent;
		std::vector<GameObject*> children;

		virtual void Init() {
			for(auto& child : children) child->Init();
		}

		virtual void Update() {
			for(auto& child : children) child->Update();
		}

		virtual void Render() {
			for(auto& child : children) child->Render();
		}
};


class Sprite : public GameObject {
	public:
		Texture2D tex;
		Color tint;
		float rotation;

		virtual void Render() {
			DrawTextureEx(tex, position, rotation, size, tint);
			GameObject::Render();
		}
};
