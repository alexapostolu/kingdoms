#include "scene.hpp"
#include "camera.hpp"

#include "SDL.h"
#include "SDL_image.h"

Scene* Scene::current_scene;
Scene* Scene::scenes[5];

Scene::Scene(SDL_Window* _window, SDL_Renderer* _renderer)
	: window(_window)
	, renderer(_renderer)
	, camera({ 0, 0 })
	, scale(1.0f)
{

}

float Scene::get_scale() const
{
	return scale;
}

void Scene::create_texture_from_png(std::string const& png)
{
	SDL_Surface* surface = IMG_Load(png.c_str());
	if (!surface)
	{
		SDL_Log("Failed to load image: %s\n", IMG_GetError());
		return;
	}

	SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
	if (!texture)
	{
		SDL_Log("Failed to create texture: %s\n", SDL_GetError());
		return;
	}
	
	SDL_FreeSurface(surface);

	textures[png] = texture;
}

void Scene::render_rectangle(
	int x, int y, int tile_w, int tile_h,
	int border_r, int border_g, int border_b, int border_a,
	int fill_r, int fill_g, int fill_b, int fill_a)
{
	SDL_Rect rect{ x - camera.x, y - camera.y, tile_w, tile_h };

	SDL_SetRenderDrawColor(renderer, fill_r, fill_g, fill_b, fill_a);
	SDL_RenderFillRect(renderer, &rect);

	SDL_SetRenderDrawColor(renderer, border_r, border_g, border_b, border_a);
	SDL_RenderDrawRect(renderer, &rect);
}

void Scene::render_texture(
	std::string const& texture,
	int x, int y, int w, int h,
	bool camera_relative)
{
	if (camera_relative) {
		SDL_Rect grass_rect = {
			x - camera.x, y - camera.y,
			w, h
		};

		SDL_RenderCopy(renderer, textures[texture], NULL, &grass_rect);
	}
	else {
		SDL_Rect grass_rect = {
			x, y,
			w, h
		};

		SDL_RenderCopy(renderer, textures[texture], NULL, &grass_rect);
	}

}