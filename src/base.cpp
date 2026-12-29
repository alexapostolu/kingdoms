#include "base.hpp"
#include "colours.hpp"
#include "math.hpp"
#include "player.hpp"
#include "common.hpp"

#include <iostream>
#include <cmath>

float lerp(float a, float b, float t) {
	return a + (b - a) * t;
}

Base::Base(
	SDL_Window* _window,
	SDL_Renderer* _renderer,
	int _screen_width, int _screen_height)
	: Scene(_window, _renderer)
	, screen_width(_screen_width), screen_height(_screen_height)
	, player(_renderer, screen_width / 2, screen_height / 2, screen_width / 32, screen_height / 32)
	, grid(_renderer, 20, 40, 0, 0)
	, house(night::create_texture_from_png(_renderer, "../../assets/house.png"))
	, font(FC_CreateFont())
{
	FC_LoadFont(font, _renderer, "../../assets/Cinzel.ttf", screen_height / 48, FC_MakeColor(255, 255, 255, 255), TTF_STYLE_NORMAL);

	grid.add_object(house, 0, 0, 8, 8);
	grid.add_object(house, 9, 0, 8, 8);
	grid.add_object(house, 10, 10, 8, 8);
}

void Base::render()
{
	render_background();

	grid.render();
	player.render();

	render_mouse_coords();
}

void Base::handle_key_press_w()
{
	player.handle_key_press_w();
}

void Base::handle_key_press_a()
{
	player.handle_key_press_a();
}

void Base::handle_key_press_s()
{
	player.handle_key_press_s();
}

void Base::handle_key_press_d()
{
	player.handle_key_press_d();
}

void Base::handle_key_press_numeric(int num)
{
	player.handle_key_press_numeric(num);
}

void Base::handle_mouse_click(int mouse_x, int mouse_y)
{
	int tile_x = (player.actual_x + 16) / 32;
	int tile_y = (player.actual_y + 16) / 32;

	if (player.inventory_tile_selected == 0)
	{
		if (player.facing == Facing::UP && grid.get_state(tile_x, tile_y - 1) == TileState::Grass)
			grid.set_state(tile_x, tile_y - 1, TileState::Tilled);
		if (player.facing == Facing::LEFT && grid.get_state(tile_x - 1, tile_y) == TileState::Grass)
			grid.set_state(tile_x - 1, tile_y, TileState::Tilled);
		if (player.facing == Facing::DOWN && grid.get_state(tile_x, tile_y + 1) == TileState::Grass)
			grid.set_state(tile_x, tile_y + 1, TileState::Tilled);
		if (player.facing == Facing::RIGHT && grid.get_state(tile_x + 1, tile_y) == TileState::Grass)
			grid.set_state(tile_x + 1, tile_y, TileState::Tilled);
	}
	else if (player.inventory_tile_selected == 1)
	{
		if (player.facing == Facing::UP && grid.get_state(tile_x, tile_y - 1) == TileState::Tilled)
			grid.set_state(tile_x, tile_y - 1, TileState::Watered);
		if (player.facing == Facing::LEFT && grid.get_state(tile_x - 1, tile_y) == TileState::Tilled)
			grid.set_state(tile_x - 1, tile_y, TileState::Watered);
		if (player.facing == Facing::DOWN && grid.get_state(tile_x, tile_y + 1) == TileState::Tilled)
			grid.set_state(tile_x, tile_y + 1, TileState::Watered);
		if (player.facing == Facing::RIGHT && grid.get_state(tile_x + 1, tile_y) == TileState::Tilled)
			grid.set_state(tile_x + 1, tile_y, TileState::Watered);
	}
}

void Base::render_background()
{
	SDL_SetRenderDrawColor(renderer, 82, 166, 84, 255);
	SDL_RenderClear(renderer);
}

void Base::render_mouse_coords()
{
	int mouse_x, mouse_y;
	SDL_GetMouseState(&mouse_x, &mouse_y);

	FC_Draw(font, renderer, screen_width - 100, screen_height / 24.0f - screen_height / 48.0f, "(%d, %d)", mouse_x, mouse_y);
}
