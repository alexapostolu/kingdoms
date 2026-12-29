#pragma once

#include "camera.hpp"

#include "SDL.h"

class Scene
{
public:
	Scene(
		SDL_Window* _window,
		SDL_Renderer* _renderer
	);

	virtual void render() = 0;

	virtual void handle_key_press_w() = 0;
	virtual void handle_key_press_a() = 0;
	virtual void handle_key_press_s() = 0;
	virtual void handle_key_press_d() = 0;
	virtual void handle_key_press_numeric(int num) = 0;

	virtual void handle_mouse_click(int mouse_x, int mouse_y) = 0;

	void camera_move(
		int x, int y
	);

	static int apply_camera_x(int x);

	static int apply_camera_y(int y);

public:
	static constexpr const int TILE_SIDE = 32;

	static Scene* current_scene;
	static Scene* scenes;

	static Camera camera;

protected:
	SDL_Window* window;
	SDL_Renderer* renderer;
};
