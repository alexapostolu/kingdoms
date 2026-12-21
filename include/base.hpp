#pragma once

#include "scene.hpp"
#include "resource_building.hpp"
#include "button.hpp"

#include "SDL.h"

#include <forward_list>

class Base : public Scene
{
public:
	Base(SDL_Window* _window, SDL_Renderer* _renderer, int sw, int sh);

public:
	void update() override;

	void render() override;

private:
	/*
	 * 
	 */
	void update_buildings();

	/*
	 * 
	 */
	void render_background();

	/*
	 * Renders all the buildings and their associated animations.
	 */
	void render_buildings();

	void render_mouse_coords();

public:
	int screen_width, screen_height;

	float x, y;

	int zoom_x, zoom_y;

	Grid grid;

	std::forward_list<ResourceBuilding> resource_buildings;

	FC_Font* font;

	unsigned int wheat;
	unsigned int wood;
};