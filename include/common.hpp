#pragma once

#include <string>

#include "SDL.h"

namespace night
{

SDL_Texture* create_texture_from_png(
	SDL_Renderer* renderer,
	std::string const& png
);

} // king::
