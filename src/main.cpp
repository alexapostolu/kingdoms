#include "scene.hpp"
#include "base.hpp"
#include "player.hpp"
#include "camera.hpp"

#include "SDL.h"

#ifdef _WIN32
	#include <windows.h>
#elif __APPLE__
	#include <ApplicationServices/ApplicationServices.h>
#elif __linux__
	#include <X11/Xlib.h>
#endif

static int get_screen_width()
{
#ifdef _WIN32
	return GetSystemMetrics(SM_CXSCREEN);
#elif __APPLE__
	CGDirectDisplayID main_display = CGMainDisplayID();
	return CGDisplayPixelsWide(mainDisplay);
#elif __linux__
	Display* display = XOpenDisplay(nullptr);
	if (display)
	{
		int width = DefaultScreenOfDisplay(display)->width;
		XCloseDisplay(display);
		return width;
	}
	else
	{
		return -1;
	}
#endif
}

int main(int argc, char* argv[])
{
	if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER) != 0)
	{
		SDL_Log("Unable to initialize SDL: %s", SDL_GetError());
		return 1;
	}

	// Get width of device, set that as width of window, then using 16:9 ration get height of window
	int screen_width = get_screen_width();
	if (screen_width == -1)
	{
		SDL_Log("Failed to get screen metrics for Linux device\n");
		SDL_Quit();
		return 1;
	}
	int screen_height = (9 * screen_width) / 16;

	SDL_Window* window;
	SDL_Renderer* renderer;

	SDL_CreateWindowAndRenderer(screen_width, screen_height, SDL_WINDOW_SHOWN, &window, &renderer);
	if (!window)
	{
		SDL_Log("Failed to create window: %s", SDL_GetError());
		SDL_Quit();
		return 1;
	}
	if (!renderer)
	{
		SDL_Log("Failed to create renderer: %s", SDL_GetError());
		SDL_Quit();
		return 1;
	}

	SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

	Player player{ screen_width / 2, screen_height / 2, (screen_width / 32), (screen_height / 32)};
	Base base(window, renderer, screen_width, screen_height);

	Scene::current_scene = &base;
	Scene::scenes[0] = &base;

	Scene::current_scene->create_texture_from_png("../../assets/player.png");

	SDL_Event event;

	enum class MouseState {
		Clicked,
		NONE
	} mouse_state = MouseState::NONE;

	Uint32 mouse_down_time;

	while (true)
	{
		SDL_PumpEvents();

		int mouse_x, mouse_y;
		SDL_GetMouseState(&mouse_x, &mouse_y);

		while (SDL_PollEvent(&event))
		{
			switch (event.type)
			{
			case SDL_MOUSEBUTTONDOWN:
			{
				mouse_down_time = SDL_GetTicks();
				mouse_state = MouseState::Clicked;

				break;
			}
			case SDL_MOUSEBUTTONUP:
			{
				mouse_state = MouseState::NONE;

				break;
			}
			case SDL_KEYDOWN:
			{
				if (event.key.type == SDL_KEYDOWN)
				{
					switch (event.key.keysym.sym)
					{
					case SDLK_w:
						player.actual_y -= 10;
						Scene::current_scene->camera.y = player.actual_y - screen_height / 2;
						break;
					case SDLK_a:
						player.actual_x -= 10;
						Scene::current_scene->camera.x = player.actual_x - screen_width / 2;
						break;
					case SDLK_s:
						player.actual_y += 10;
						Scene::current_scene->camera.y = player.actual_y - screen_height / 2;
						break;
					case SDLK_d:
						player.actual_x += 10;
						Scene::current_scene->camera.x = player.actual_x - screen_width / 2;
						break;
					default:
						break;
					}
				}
				break;
			}

			case SDL_QUIT:
				goto END_GAME_LOOP;
			}
		}

		Scene::current_scene->update();
		Scene::current_scene->render();

		// Render player background
		Scene::current_scene->render_rectangle(
			(player.actual_x + 16) / 32 * 32,
			(player.actual_y + 16) / 32 * 32,
			Scene::TILE_SIDE, Scene::TILE_SIDE,
			0, 0, 0, 0,
			150, 150, 150, 122
		);

		// Render player
		Scene::current_scene->render_texture("../../assets/player.png",
			screen_width / 2, screen_height / 2 - 48,
			Scene::TILE_SIDE, Scene::TILE_SIDE * 2,
			false
		);
		//SDL_Rect pos = { screen_width / 2 - 13, screen_height / 2 - 13, 25, 25 };
		//SDL_SetRenderDrawColor(renderer, 0, 137, 255, 255);
		//SDL_RenderFillRect(renderer, &pos);

		SDL_RenderPresent(renderer);
	}

END_GAME_LOOP:;

	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();

	return 0;
}
