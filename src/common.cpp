#include "common.hpp"

#include "SDL.h"
#include "SDL_image.h"

SDL_Texture* night::create_texture_from_png(SDL_Renderer* renderer, std::string const& png)
{
	SDL_Surface* surface = IMG_Load(png.c_str());
	if (!surface)
	{
		SDL_Log("Failed to load image: %s\n", IMG_GetError());
		return nullptr;
	}

	SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
	if (!texture)
	{
		SDL_Log("Failed to create texture: %s\n", SDL_GetError());
		return nullptr;
	}

	SDL_FreeSurface(surface);

	return texture;
}
