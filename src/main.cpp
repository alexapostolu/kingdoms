#include "scene.hpp"
#include "base.hpp"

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

	Base base(window, renderer, screen_width, screen_height);
	Scene::current_scene = &base;

	SDL_Event event;

	enum class MouseState {
		Click,
		Hold,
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

				if (mouse_state == MouseState::NONE && SDL_GetTicks() - mouse_down_time > 200)
					mouse_state = MouseState::Hold;

				break;
			}
			case SDL_MOUSEBUTTONUP:
			{
				if (SDL_GetTicks() - mouse_down_time < 200)
				{
					Scene::current_scene->handle_mouse_click(mouse_x, mouse_y);
					mouse_state = MouseState::NONE;
				}
				else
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
						Scene::current_scene->handle_key_press_w();
						break;
					case SDLK_a:
						Scene::current_scene->handle_key_press_a();
						break;
					case SDLK_s:
						Scene::current_scene->handle_key_press_s();
						break;
					case SDLK_d:
						Scene::current_scene->handle_key_press_d();
						break;

					case SDLK_0:
					case SDLK_1:
					case SDLK_2:
					case SDLK_3:
					case SDLK_4:
					case SDLK_5:
					case SDLK_6:
					case SDLK_7:
					case SDLK_8:
					case SDLK_9:
						Scene::current_scene->handle_key_press_numeric(static_cast<int>(event.key.keysym.sym) - static_cast<int>(SDLK_0));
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

		Scene::current_scene->render();

		SDL_RenderPresent(renderer);
	}

END_GAME_LOOP:;

	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();

	return 0;
}
