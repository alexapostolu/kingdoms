#pragma once

#include "object.hpp"
#include "building.hpp"

#include "SDL.h"

#include <optional>
#include <string>
#include <vector>

enum class TileState
{
	Occupied,
	Grass,
	Tilled,
	Watered
};

struct Tile
{
	int x, y;
	TileState state;
};

class Grid : private Object
{
public:
	Grid(
		SDL_Renderer* _renderer,
		int _rows, int _columns,
		int starting_x, int starting_y
	);

public:
	std::optional<TileState> get_state(int tile_x, int tile_y);
	void set_state(int tile_x, int tile_y, TileState state);

	void add_object(
		SDL_Texture* texture,
		int tile_x, int tile_y,
		int tile_width, int tile_height
	);

public:
	void render();

public:
	SDL_Renderer* renderer;

	int rows, columns;
	std::vector<std::vector<Tile>> tiles;

	std::vector<Building> buildings;

private:
	SDL_Texture* grass_tile;
	SDL_Texture* soil_tile;
	SDL_Texture* soil_watered_tile;
};