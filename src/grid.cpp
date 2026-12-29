#include "grid.hpp"

#include "scene.hpp"
#include "common.hpp"

#include "SDL.h"
#include "SDL_image.h"

#include <optional>
#include <cassert>

Grid::Grid(
	SDL_Renderer* _renderer,
	int _rows, int _columns,
	int starting_x, int starting_y)
	: renderer(_renderer)
	, rows(_rows), columns(_columns)
{
	tiles.resize(rows);
	for (int y = 0; y < rows; ++y)
	{
		tiles[y].resize(columns);
		for (int x = 0; x < columns; ++x)
		{
			tiles[y][x] = {
				starting_x + (32 * x),
				starting_y + (32 * y),
				TileState::Grass
			};
		}
	}

	grass_tile = night::create_texture_from_png(renderer, "../../assets/grass.png");
	soil_tile = night::create_texture_from_png(renderer, "../../assets/soil.png");
	soil_watered_tile = night::create_texture_from_png(renderer, "../../assets/soil_watered.png");
}

std::optional<TileState> Grid::get_state(int tile_x, int tile_y)
{
	if (tile_x < 0 || tile_x >= columns || tile_y < 0 || tile_y >= rows)
		return std::nullopt;

	return tiles[tile_y][tile_x].state;
}

void Grid::set_state(int tile_x, int tile_y, TileState state)
{
	assert(tile_x >= 0 && tile_x < columns && tile_y >= 0 && tile_y < rows);

	tiles[tile_y][tile_x].state = state;
}

void Grid::add_object(
	SDL_Texture* texture,
	int tile_x, int tile_y,
	int tile_width, int tile_height)
{
	for (int y = 0; y < tile_height; ++y)
	{
		for (int x = 0; x < tile_width; ++x)
			tiles[tile_y + y][tile_x + x].state = TileState::Occupied;
	}

	buildings.emplace_back(Building{ texture, tile_width, tile_height, tiles[tile_y][tile_x].x, tiles[tile_y][tile_x].y });
}

void Grid::render()
{
	for (int i = 0; i < rows; ++i)
	{
		for (int j = 0; j < columns; ++j)
		{
            if (tiles[i][j].state == TileState::Occupied)
            {
				SDL_Rect rect{ Scene::apply_camera_x(tiles[i][j].x), Scene::apply_camera_y(tiles[i][j].y), Scene::TILE_SIDE, Scene::TILE_SIDE };

				SDL_SetRenderDrawColor(renderer, 200, 200, 200, 180);
				SDL_RenderFillRect(renderer, &rect);

				SDL_SetRenderDrawColor(renderer, 160, 160, 160, 120);
				SDL_RenderDrawRect(renderer, &rect);
            }
			else if (tiles[i][j].state == TileState::Tilled)
			{
				SDL_Rect grass_rect = {
					Scene::apply_camera_x(tiles[i][j].x), Scene::apply_camera_y(tiles[i][j].y),
					Scene::TILE_SIDE, Scene::TILE_SIDE
				};

				SDL_RenderCopy(renderer, soil_tile, NULL, &grass_rect);
			}
			else if (tiles[i][j].state == TileState::Watered)
			{
				SDL_Rect grass_rect = {
					Scene::apply_camera_x(tiles[i][j].x), Scene::apply_camera_y(tiles[i][j].y),
					Scene::TILE_SIDE, Scene::TILE_SIDE
				};

				SDL_RenderCopy(renderer, soil_watered_tile, NULL, &grass_rect);
			}
            else
            {
				SDL_Rect grass_rect = {
					Scene::apply_camera_x(tiles[i][j].x), Scene::apply_camera_y(tiles[i][j].y),
					Scene::TILE_SIDE, Scene::TILE_SIDE
				};

				SDL_RenderCopy(renderer, grass_tile, NULL, &grass_rect);
            }
		}
	}

	for (auto const& building : buildings)
	{
		SDL_Rect grass_rect = {
			Scene::apply_camera_x(building.x), Scene::apply_camera_y(building.y),
			building.tile_width * Scene::TILE_SIDE, building.tile_height * Scene::TILE_SIDE
		};

		SDL_RenderCopy(renderer, building.texture, NULL, &grass_rect);
	}
}