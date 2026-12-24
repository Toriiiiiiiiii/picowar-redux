#include <raylib.h>

int main(int argc, char **argv) {
	SetConfigFlags(FLAG_FULLSCREEN_MODE);
	InitWindow(GetScreenWidth(), GetScreenHeight(), "Hello, World!");

	while(!WindowShouldClose()) {
		BeginDrawing();
		ClearBackground(WHITE);
		EndDrawing();
	}

	CloseWindow();
	return 0;
}
