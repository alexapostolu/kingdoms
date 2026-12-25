#pragma once

#include "camera.hpp"

#include <cstdint>
#include <string>
#include <unordered_map>

#include "SDL.h"

/*
 * The Scene class manages the camera and rendering of a scene.
 * 
 * To create a new scene, inherit from this class. All subclasses on a scene that need to render
 * themselves should have a reference to the scene class they are in.
 */
class Scene
{
public:
	Scene(SDL_Window* _window, SDL_Renderer* _renderer);
	/*
	 * 
	 */
	virtual void update() = 0;

	/*
	 * 
	 */
	virtual void render() = 0;

	/*
	 *
	 */
	float get_scale() const;

	/*
	 * To be called in the constructor of the derived class.
	 */
	void create_texture_from_png(
		std::string const& png
	);

	void render_rectangle(
		int x, int y, int tile_w, int tile_h,
		int border_r, int border_g, int border_b, int border_a,
		int fill_r, int fill_g, int fill_b, int fill_a
	);

	void render_texture(
		std::string const& texture,
		int x, int y, int w, int h,
		bool camera_relative = true
	);

public:
	static Scene* current_scene;
	static Scene* scenes[5];

public:
	static constexpr const int TILE_SIDE = 32;

	SDL_Window* window;
	SDL_Renderer* renderer;
	Camera camera;

	std::unordered_map<std::string, SDL_Texture*> textures;

	float scale;
};