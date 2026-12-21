#pragma once

#include "scene.hpp"
#include "object.hpp"

#include "SDL.h"

#include <array>

struct Tile
{
	float x, y;
	bool occupied;
};

class Grid : private Object
{
public:
	explicit Grid(Scene& _scene, int screen_width_mid, int screen_height_mid);

public:
	void render(SDL_Renderer* renderer, float scale);

public:
	static constexpr int WIDTH = 40;
	static constexpr int HEIGHT = 20;

	Scene& scene;

	std::array<std::array<Tile, WIDTH>, HEIGHT> data;
};