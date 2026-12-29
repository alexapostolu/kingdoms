#include "scene.hpp"
#include "camera.hpp"

#include "SDL.h"

Scene* Scene::current_scene = nullptr;
Camera Scene::camera = { 0, 0 };

Scene::Scene(
	SDL_Window* _window,
	SDL_Renderer* _renderer)
	: window(_window)
	, renderer(_renderer)
{

}

void Scene::camera_move(int x, int y)
{
	camera.x += x;
	camera.y += y;
}

int Scene::apply_camera_x(int x)
{
	return x - camera.x;
}

int Scene::apply_camera_y(int y)
{
	return y - camera.y;
}
