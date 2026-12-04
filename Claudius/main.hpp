#pragma once
#include <stdexcept>

class Window {
private:
    SDL_Window* window_ = nullptr;
public:
    Window(std::string title, int x, int y, int w, int h, Uint32 flags)
    {
        window_ = SDL_CreateWindow(title.c_str(), x, y, w, h, flags);
        if (window_ == nullptr)
        {
            throw std::runtime_error(SDL_GetError());
        }
    }
    ~Window()
    {
        SDL_DestroyWindow(window_);
    }
    SDL_Window* GetWindow() const noexcept
    {
        return window_;
    }
};


class Renderer
{
private:
    SDL_Renderer* renderer_ = nullptr;

public:
    Renderer() noexcept
    {
        renderer_ = nullptr;
    }
    Renderer(const Window& window, int index, Uint32 flags)
    {
        renderer_ = SDL_CreateRenderer(window.GetWindow(), index, flags);

        if (renderer_ == nullptr)
        {
            throw std::runtime_error(SDL_GetError());
        }
    }
    ~Renderer()
    {
        SDL_DestroyRenderer(renderer_);
    }
    SDL_Renderer* GetRenderer() const noexcept
    {
        return renderer_;
    }
};
