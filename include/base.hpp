#pragma once

#include "scene.hpp"
#include "grid.hpp"
#include "player.hpp"

#include "SDL.h"
#include "SDL_FontCache.h"

class Base : public Scene
{
public:
	Base(
		SDL_Window* _window,
		SDL_Renderer* _renderer,
		int _screen_width, int _screen_height
	);

public:
	void render() override;

	void handle_key_press_w() override;
	void handle_key_press_a() override;
	void handle_key_press_s() override;
	void handle_key_press_d() override;
	void handle_key_press_numeric(int num) override;

	void handle_mouse_click(int mouse_x, int mouse_y) override;

private:
	void render_background();

	void render_mouse_coords();

public:
	int screen_width, screen_height;

	Player player;
	Grid grid;
	SDL_Texture* house;

	FC_Font* font;

	unsigned int wheat;
	unsigned int wood;
};