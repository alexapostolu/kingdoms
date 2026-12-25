#include "resource_building.hpp"
#include "colours.hpp"
#include "math.hpp"

#include <algorithm>
#include <math.h>
#include <stdlib.h>
#include <cassert>
#include <string>

#include "SDL.h"
#include "SDL_Image.h"
#include "SDL_FontCache.h"

void resource_building_type_to_image(ResourceBuildingType type, std::string& image, std::string& image_resource)
{
	switch (type)
	{
	case ResourceBuildingType::FARMHOUSE:
		image = "../../assets/house.png";
		image_resource = "../../assets/wheat.png";
		break;
	case ResourceBuildingType::LUMBERMILL:
		image = "../../assets/lumbermill.png";
		image_resource = "../../assets/wood.png";
		break;
	}
}

ResourceBuilding::ResourceBuilding(
	ResourceBuildingType _type,
	Scene& _scene,
	Grid& _grid,
	int _grid_pos_x,
	int _grid_pos_y,
	float _scale,
	FC_Font* _font,
	int _tiles_x, int _tiles_y)
	: scene(_scene)
	, type(_type)
	, grid(_grid)
	, grid_pos_x(_grid_pos_x)
	, grid_pos_y(_grid_pos_y)
	, texture(nullptr), texture_width(-1), texture_height(-1)
	, display_resource(false)
	, resource_amount(0), resource_per_sec(0), resource_capacity(500)
	, information_width(0)
	, font(_font)
	, tiles_x(_tiles_x), tiles_y(_tiles_y)
{
	std::string image;
	std::string resource_image;
	resource_building_type_to_image(_type, image, resource_image);

	scene.create_texture_from_png(image);

	assert(grid_pos_y + tiles_y < grid.ROWS);
	assert(grid_pos_x + tiles_x < grid.COLS);
	for (int y = 0; y < tiles_y; ++y)
	{
		for (int x = 0; x < tiles_x; ++x)
			grid.set_occupied(grid_pos_x + x, grid_pos_y + y, true);
	}
}

void ResourceBuilding::init_resource_timer()
{
	SDL_AddTimer(3000, ResourceBuilding::resource_callback, this);
}

void ResourceBuilding::pan(float dx, float dy)
{
	grid_pos_x += dx;
	grid_pos_y += dy;
}

void ResourceBuilding::mouse_wheel(int mouse_x, int mouse_y, float scale_ratio)
{
	grid_pos_x = (grid_pos_x - mouse_x) * scale_ratio + mouse_x;
	grid_pos_y = (grid_pos_y - mouse_y) * scale_ratio + mouse_y;
}

void ResourceBuilding::render(SDL_Renderer* renderer, float scale)
{
	std::string img1, img2;
	resource_building_type_to_image(type, img1, img2);

	float half = (tiles_x * 32 * scale) / 2.0f;

	// Render building
	float w = tiles_x * 32;
	float h = texture_height * (w / texture_width);
	scene.render_texture(img1, grid_pos_x * 32, (grid_pos_y + tiles_y) * 32 - h, w, h);
}

void ResourceBuilding::update()
{
	resource_amount = fmin(resource_capacity, resource_amount + resource_per_sec);
}

Uint32 ResourceBuilding::resource_callback(Uint32 interval, void* obj)
{
	auto* farmhouse = static_cast<ResourceBuilding*>(obj);
	
	farmhouse->resource_amount += farmhouse->resource_per_sec;
	farmhouse->display_resource = farmhouse->resource_amount >= 50;

	return interval;
}

ResourceBuildingType ResourceBuilding::get_type() const { return type; }

int ResourceBuilding::get_tiles_x() const { return tiles_x; }

int ResourceBuilding::get_tiles_y() const { return tiles_y; }

float ResourceBuilding::get_width(float scale) const { return tiles_x * (32 * scale); }

float ResourceBuilding::get_height(float scale) const { return tiles_y * (25 * scale); }

float ResourceBuilding::get_pos_x() const
{
	return grid_pos_x;
}

float ResourceBuilding::get_pos_y() const
{
	return grid_pos_y;
}

