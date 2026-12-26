#pragma once
#include <stdlib.h>

#include "GameObject.h"

typedef struct {
	char *tileName;

	double smallArmsCover;
	double explosivesCover;
	double concealment;
	double visibility;
	double speed;

	Texture2D *tex;
} MapTile;

class BattleMap : public GameObject {
	public:
		unsigned int width, height;
		unsigned int tileResolution = 16;
		unsigned int tileScale = 5;

		static MapTile grass, trench;
		static Texture2D grassTex, trenchTex;
		static bool loadedTiles;
		static void loadTiles();

		MapTile **map;

		BattleMap(unsigned int width, unsigned int height);

		void Render() override;

		MapTile* getTileAt(int x, int y) {
			if(x < 0 || x >= width || y < 0 || y >= height) return nullptr;
			return map[x + y*width];
		}
};
