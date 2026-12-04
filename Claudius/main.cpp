#include "SDL.h"
#include "RenderManager.h"
#include "Game.h"
#include "Transform.h"
#include "main.hpp"

#undef main

constexpr int FPS = 20;
constexpr float TARGET_FRAME_TIME = 1000.f / FPS;
int width = 500;
int height = 500;

int main()
{
	SDL_Init(SDL_INIT_EVERYTHING);

	Window window("Base", 0, 0, 0, 0, SDL_WindowFlags::SDL_WINDOW_RESIZABLE);

	Renderer renderer(window, -1, SDL_RendererFlags::SDL_RENDERER_ACCELERATED);

	bool running = true;
	RenderManager renderManager;
	Game game;

	std::string title = "";
	game.Enter(width, height, title);
	SDL_SetWindowSize(window.GetWindow(), width, height);
	SDL_SetWindowTitle(window.GetWindow(), title.c_str());
	SDL_SetWindowPosition(window.GetWindow(), SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);

	float dt = 1.f / static_cast<float>(FPS);
	while (running)
	{
		Uint32 frameStart = SDL_GetTicks();

		SDL_Event e;
		while (SDL_PollEvent(&e))
		{
			switch (e.type)
			{
			case SDL_QUIT:
				running = false;
				break;
			case SDL_KEYDOWN:
				if (!e.key.repeat)
					game.OnKeyDown(e.key.keysym.sym);
				break;
			}
		}

		game.Update(dt);
		game.Render(renderManager);

		SDL_SetRenderDrawColor(renderer.GetRenderer(), 0, 0, 0, 0);
		SDL_RenderClear(renderer.GetRenderer());

		for (auto&& entry : renderManager.rectEntries)
		{
			SDL_SetRenderDrawColor(renderer.GetRenderer(), entry.color.r, entry.color.g, entry.color.b, entry.color.a);

			SDL_Rect rect{ static_cast<int>(entry.trans.position.x),
						   static_cast<int>(entry.trans.position.y),
						   entry.rect.w,
						   entry.rect.h };

			SDL_RenderFillRect(renderer.GetRenderer(), &rect);
		}
		SDL_RenderPresent(renderer.GetRenderer());
		renderManager.Clear();

		Uint32 frameTime = SDL_GetTicks() - frameStart;

		if (frameTime < TARGET_FRAME_TIME)
			SDL_Delay(static_cast<Uint32>(TARGET_FRAME_TIME - frameTime));
	}

	return 0;
}
