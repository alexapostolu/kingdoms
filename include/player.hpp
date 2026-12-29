#pragma once

#include "SDL.h"

#include <array>

enum class Facing
{
	UP, DOWN, LEFT, RIGHT,
};

struct InventoryTile
{
	SDL_Texture* texture;
	SDL_Rect rect;
};

class Player
{
public:
	Player(SDL_Renderer* _renderer, int _actual_x, int _actual_y, int _grid_x, int _grid_y);

public:
	void handle_key_press_w();
	void handle_key_press_a();
	void handle_key_press_s();
	void handle_key_press_d();
	void handle_key_press_numeric(int num);

	void handle_mouse_click(int mouse_x, int mouse_y);

	void render();

public:
	int window_x, window_y;
	int actual_x, actual_y;
	int grid_x, grid_y;

	Facing facing;

	int inventory_tile_selected;
	std::array<InventoryTile, 10> inventory;

private:
	SDL_Renderer* renderer;

	SDL_Texture* player_t;
	SDL_Texture* inventory_tile_t;
	SDL_Texture* inventory_tile_selected_t;
	SDL_Texture* hoe_t;
};