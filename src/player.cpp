#include "player.hpp"

#include "scene.hpp"
#include "common.hpp"

Player::Player(SDL_Renderer* _renderer, int _actual_x, int _actual_y, int _grid_x, int _grid_y)
	: renderer(_renderer)
	, window_x (_actual_x), window_y(_actual_y)
	, actual_x(_actual_x), actual_y(_actual_y)
	, grid_x(_grid_x), grid_y(_grid_y)
	, facing(Facing::UP)
	, inventory_tile_selected(0)
{
	player_t = night::create_texture_from_png(renderer, "../../assets/player.png");
	inventory_tile_t = night::create_texture_from_png(renderer, "../../assets/inventory_tile.png");
	inventory_tile_selected_t = night::create_texture_from_png(renderer, "../../assets/inventory_tile_selected.png");
	hoe_t = night::create_texture_from_png(renderer, "../../assets/hoe.png");

	for (int i = 0; i < inventory.size(); ++i)
	{
		inventory[i] = {
			nullptr,
			{ window_x - (4 - i) * Scene::TILE_SIDE, (window_y * 2) - Scene::TILE_SIDE * 2,
			  Scene::TILE_SIDE, Scene::TILE_SIDE }
		};
	}

	inventory[0].texture = hoe_t;
}

void Player::handle_key_press_w()
{
	actual_y -= 10;
	facing = Facing::UP;

	Scene::current_scene->camera_move(0, -10);
}

void Player::handle_key_press_a()
{
	actual_x -= 10;
	facing = Facing::LEFT;

	Scene::current_scene->camera_move(-10, 0);
}

void Player::handle_key_press_s()
{
	actual_y += 10;
	facing = Facing::DOWN;

	Scene::current_scene->camera_move(0, 10);
}

void Player::handle_key_press_d()
{
	actual_x += 10;
	facing = Facing::RIGHT;

	Scene::current_scene->camera_move(10, 0);
}

void Player::handle_key_press_numeric(int num)
{
	if (num < 0 || num > 9)
		return;

	inventory_tile_selected = (num + 1) % 10;
}

void Player::render()
{
	// Background

	SDL_Rect rect{
		Scene::apply_camera_x((actual_x + 16) / 32 * 32), Scene::apply_camera_y((actual_y + 16) / 32 * 32),
		Scene::TILE_SIDE, Scene::TILE_SIDE
	};

	SDL_SetRenderDrawColor(renderer, 150, 150, 150, 120);
	SDL_RenderFillRect(renderer, &rect);

	// Player

	SDL_Rect player_rect = {
		window_x, window_y - 48,
		Scene::TILE_SIDE, Scene::TILE_SIDE * 2
	};

	SDL_RenderCopy(renderer, player_t, NULL, &player_rect);

	// Inventory

	for (int i = 0; i < 10; ++i)
	{
		SDL_Texture* inventory_tile = (i == inventory_tile_selected)
			? inventory_tile_selected_t
			: inventory_tile_t;

		SDL_RenderCopy(renderer, inventory_tile, NULL, &inventory[i].rect);

		if (inventory[i].texture)
			SDL_RenderCopy(renderer, inventory[i].texture, NULL, &inventory[i].rect);
	}
}
