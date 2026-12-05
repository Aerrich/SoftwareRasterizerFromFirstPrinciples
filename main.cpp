#define UNICODE

#include <format>
#include <iostream>
#include "Mesh.hh"
#include "Window.hh"
#include "Camera.hh"
#include <vector>
#include "Object.hh"
#include "Timer.hh"
#include "Renderer.hh"
#include "Scene.hh"

int main() {
    SR::Window window{1080, 720};

    SR::Camera camera{{0,0,-5}, {0,0,1}, {0,1,0}};

    SR::Scene scene{};

    SR::Mesh cube("Cube.obj");

    SR::Renderer renderer{window, camera};

    SR::Object cube1(cube);

    SR::Object cube2(cube);
    cube2.scale({0.3, 0.3, 0.3});
    cube2.moveTo({2, 0, 0});
    scene.submit(cube1);
    scene.submit(cube2);

    SR::Timer frameTimer;
    unsigned int frameCount = 0;
    float elapsedTime = 0.0;
    float fps = 0.0;

    while (window.processEvents())
    {

        frameTimer.start();

        float angle = 0.1f * 360.0f / 2.0f * 3.14f;

        cube1.transform(
            {
                {
                    {std::cos(angle), 0, std::sin(angle), 0},
                    {0, 1, 0, 0},
                    {-std::sin(angle), 0, std::cos(angle), 0},
                    {0, 0, 0, 1}
                }
            }
        );

        renderer.render(scene);

        window.redraw();

        frameTimer.stop();

        frameCount++;
        elapsedTime += frameTimer.elapsedSeconds();

        if (elapsedTime >= 1.0) {
            fps = frameCount / elapsedTime;
            window.setTitle(std::to_string(static_cast<int>(fps)));
            frameCount = 0;
            elapsedTime = 0.0;
        }

        frameTimer.reset();

    }

    window.close();

    return 0;

}
