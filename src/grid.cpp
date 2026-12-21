#include "grid.hpp"

#include "SDL.h"
#include "SDL_image.h"

const float width = 32.0f;

Grid::Grid(Scene& _scene, int screen_width_mid, int screen_height_mid)
	: scene(_scene)
{
	float starting_x = 0;
	float starting_y = 0;

	for (int i = 0; i < HEIGHT; ++i)
	{
		for (int j = 0; j < WIDTH; ++j)
		{
			data[i][j] = {
				starting_x + (width * j),
				starting_y + (width * i)
			};
		}
	}

	scene.create_texture_from_png("../../assets/grass.png");
}

void Grid::render(SDL_Renderer* renderer, float scale)
{
	for (int i = 0; i < HEIGHT; ++i)
	{
		for (int j = 0; j < WIDTH; ++j)
		{
            if (data[i][j].occupied)
            {
				scene.render_rectangle(
					data[i][j].x, data[i][j].y, width, width,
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

				scene.render_rectangle(
					data[i][j].x, data[i][j].y, width, width,
					0, 0, 0, 180,
					0, 0, 0, 0
				);
            }
		}
	}
}