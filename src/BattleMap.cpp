#include "BattleMap.h"

MapTile BattleMap::grass, BattleMap::trench;
Texture2D BattleMap::grassTex, BattleMap::trenchTex;
bool BattleMap::loadedTiles = false;

BattleMap::BattleMap(unsigned int width, unsigned int height)
	: width(width), height(height) {
	map = (MapTile**)malloc(width * height * sizeof(MapTile*));

	if(!BattleMap::loadedTiles) BattleMap::loadTiles();

	for(int x = 0; x < width; ++x) {
		for(int y = 0; y < height; ++y) {
			map[x + y*width] = &grass;
		}
	}

	for(int x = 2; x < 8; ++x) {
		map[x + 5*width] = &trench;
	}
	for(int y = 2; y < 5; ++y) {
		map[5 + y*width] = &trench;
	}
}

void BattleMap::Render() {
	int minX = 0, minY = 0;
	
	for(int x = minX; x < width; ++x) {
		for(int y = minY; y < height; ++y) {
			MapTile* tile = getTileAt(x, y);
			if(!tile) return;
	
			int top = getTileAt(x, y-1) != nullptr && getTileAt(x, y-1) == tile;
			int right = getTileAt(x+1, y) != nullptr && getTileAt(x+1, y) == tile;
			int bottom = getTileAt(x, y+1) != nullptr && getTileAt(x, y+1) == tile;
			int left = getTileAt(x-1, y) != nullptr && getTileAt(x-1, y) == tile;
			int index = top | (right << 1) | (bottom << 2) | (left << 3);
	
			Rectangle source = (Rectangle) {
				(float)index * (float)tileResolution, 0, (float)tileResolution, (float)tileResolution
			};
	
			//DrawTextureRec(*tile->tex, source,
			//	(Vector2){(float)x*(float)tileResolution*(float)tileScale, (float)y*(float)tileResolution*(float)tileScale}, WHITE);

			DrawTexturePro(*tile->tex, source,
					(Rectangle) {(float)x * (float)tileResolution * (float)tileScale, (float)y * (float)tileResolution * (float)tileScale,
					             (float)tileResolution * (float)tileScale, (float)tileResolution * (float)tileScale},
					(Vector2){0,0}, 0, WHITE);
		}
	}
}

void BattleMap::loadTiles() {
	loadedTiles = true;

	grassTex = LoadTexture("res/tiles/grass.png");
	trenchTex = LoadTexture("res/tiles/trench.png");

	grass = (MapTile){
		(char*)"Grass",
		0, 0, 0, 1, 0.75,
		&grassTex
	};

	trench = (MapTile){
		(char*)"Trench",
		0.75, 0.6, 0.5, 0.75, 0.75,
		&trenchTex
	};
}
