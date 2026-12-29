#pragma once

#include "SDL.h"

struct Building
{
	SDL_Texture* texture;
	int tile_width, tile_height;

	int x, y;
};
