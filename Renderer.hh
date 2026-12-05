//
// Created by erikz on 05.12.2026.
//

#pragma once
#include "Window.hh"
#include "Camera.hh"
#include "Scene.hh"


namespace SR
{
    class Renderer
    {

    public:
        Renderer(Window& window, Camera& camera);
        void render(Scene& scene);

    private:

        Window& window;
        Camera& camera;

    };
}

