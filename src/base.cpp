#include "base.hpp"
#include "colours.hpp"
#include "math.hpp"

#include <iostream>
#include <cmath>

float lerp(float a, float b, float t) {
	return a + (b - a) * t;
}

Base::Base(SDL_Window* _window, SDL_Renderer* _renderer, int sw, int sh)
	: Scene(_window, _renderer)
	, screen_width(sw), screen_height(sh)
	, grid(*this, screen_width / 2, screen_height / 2)
	, x(screen_width / 2), y(screen_height / 2)
	, font(FC_CreateFont())
	, wheat(0), wood(0)
	, zoom_x(0), zoom_y(0)
{
	FC_LoadFont(font, renderer, "../../assets/Cinzel.ttf", screen_height / 48, FC_MakeColor(255, 255, 255, 255), TTF_STYLE_NORMAL);

	resource_buildings = {
		ResourceBuilding(ResourceBuildingType::FARMHOUSE, renderer, grid, camera, 0, 0, scale, font, 3, 3),
		ResourceBuilding(ResourceBuildingType::FARMHOUSE, renderer, grid, camera, 4, 0, scale, font, 3, 3),
		ResourceBuilding(ResourceBuildingType::LUMBERMILL, renderer, grid, camera, 5, 5, scale, font, 4, 4)
	};

	for (auto& resource_building : resource_buildings)
		resource_building.init_resource_timer();
}

void Base::update()
{
	static float const PAN_X_MIN = 0;
	static float const PAN_X_MAX = screen_width;

	static float const PAN_Y_MIN = 0;
	static float const PAN_Y_MAX = screen_height;

	float const SCALE_MIN = 0.7f;
	float const SCALE_MAX = 6.0f;

	// 60 fps
	float t = 0.01f * 0.016f * 60.0f;

	update_buildings();

	float dscale = 0.0f;

	if (scale < SCALE_MIN)
	{
		float newScale = lerp(scale, SCALE_MIN, t);
		dscale = newScale - scale;
		scale = newScale;
		if (scale > SCALE_MIN) scale = SCALE_MIN;
	}
	else if (scale > SCALE_MAX)
	{
		float newScale = lerp(scale, SCALE_MAX, t);
		dscale = newScale - scale;
		scale = newScale;
		if (scale < SCALE_MAX) scale = SCALE_MAX;
	}

	float scale_ratio = scale / (scale - dscale);
	for (auto& resource_building : resource_buildings)
		resource_building.mouse_wheel(zoom_x, zoom_y, scale_ratio);
}

void Base::render()
{
	render_background();

	grid.render(renderer, scale);

	render_buildings();

	render_mouse_coords();
}

void Base::update_buildings()
{
	for (auto& resource_building : resource_buildings)
		resource_building.update();
}

void Base::render_background()
{
	SDL_SetRenderDrawColor(renderer, 82, 166, 84, 255);
	SDL_RenderClear(renderer);
}

void Base::render_buildings()
{
	for (auto& resource_building : resource_buildings)
		resource_building.render(renderer, scale);
}

void Base::render_mouse_coords()
{
	int mouse_x, mouse_y;
	SDL_GetMouseState(&mouse_x, &mouse_y);

	FC_Draw(font, renderer, screen_width - 100, screen_height / 24.0f - screen_height / 48.0f, "(%d, %d)", mouse_x, mouse_y);
}
