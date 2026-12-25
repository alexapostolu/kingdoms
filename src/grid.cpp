#include "grid.hpp"

#include "SDL.h"
#include "SDL_image.h"

#include <cassert>

Grid::Grid(Scene& _scene, int screen_width_mid, int screen_height_mid)
	: scene(_scene)
{
	float starting_x = 0;
	float starting_y = 0;

	for (int i = 0; i < ROWS; ++i)
	{
		for (int j = 0; j < COLS; ++j)
		{
			data[i][j] = {
				starting_x + (32 * j),
				starting_y + (32 * i)
			};
		}
	}

	scene.create_texture_from_png("../../assets/grass.png");
}

void Grid::set_occupied(int x, int y, bool occupied)
{
	assert(x >= 0 && x < COLS && y >= 0 && y < ROWS);

	data[y][x].occupied = occupied;
}

void Grid::render(SDL_Renderer* renderer, float scale)
{
	for (int i = 0; i < ROWS; ++i)
	{
		for (int j = 0; j < COLS; ++j)
		{
            if (data[i][j].occupied)
            {
				scene.render_rectangle(
					data[i][j].x, data[i][j].y, Scene::TILE_SIDE, Scene::TILE_SIDE,
					160, 160, 160, 120,
					202, 202, 202, 180
				);
            }
            else
            {
				scene.render_texture(
					"../../assets/grass.png",
					data[i][j].x, data[i][j].y, Scene::TILE_SIDE, Scene::TILE_SIDE
				);
            }
		}
	}
}