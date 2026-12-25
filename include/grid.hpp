#pragma once

#include "scene.hpp"
#include "object.hpp"

#include "SDL.h"

#include <array>

struct Tile
{
	float x, y;
	bool occupied;
	bool soil;
};

class Grid : private Object
{
public:
	explicit Grid(Scene& _scene, int screen_width_mid, int screen_height_mid);

public:
	void set_occupied(int tile_x, int tile_y, bool occupied);
	void set_soil(int tile_x, int tile_y, bool soil);

public:
	void render(SDL_Renderer* renderer, float scale);

public:
	static constexpr int COLS = 40;
	static constexpr int ROWS = 20;
	static constexpr int tile_width = 1;
	static constexpr int tile_height = 1;

	Scene& scene;

	std::array<std::array<Tile, COLS>, ROWS> data;
};