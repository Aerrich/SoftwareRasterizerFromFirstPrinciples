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
#include "Input.hh"
#include "Keys.hh"

int main() {

    SR::Input input{};

    SR::Window window{1080, 720, input};

    SR::Camera camera{{0,0,-5}, {0,0,1}, {0,1,0}, PI / 2, 1.0f, 10.0f};

    SR::Scene scene{};

    SR::Mesh cube("Cube.obj");

    SR::Renderer renderer{window, camera};

    SR::Object cube1(cube);

    SR::Object cube2(cube);
    cube2.scale({0.3, 0.3, 0.3});
    cube2.moveTo({2, 0, 0});
    scene.insert(cube1);
    scene.insert(cube2);

    SR::Timer frameTimer;
    unsigned int frameCount = 0;
    float elapsedTime = 0.0;
    float fps = 0.0;

    float dt = 0.0f;

    float speed = 10.0f;
    float mouseSpeed = 0.1f;

    while (window.processEvents())
    {

        frameTimer.start();

        if (input.isCaptureActive())
        {
            if (input.isKeyDown(Key::W)) camera.move(camera.getLookAt(), dt, speed);
            if (input.isKeyDown(Key::S)) camera.move(camera.getLookAt() * (-1.0f), dt, speed);
            if (input.isKeyDown(Key::D)) camera.move(camera.getRight(), dt, speed);
            if (input.isKeyDown(Key::A)) camera.move(camera.getRight() * (-1.0f), dt, speed);
            if (input.isKeyDown(Key::Space)) camera.move(camera.getUp(), dt, speed);
            if (input.isKeyDown(Key::Shift)) camera.move(camera.getUp() * (-1.0f), dt, speed);
            if (input.isKeyDown(Key::Escape)) window.deactivateCapture();
            camera.fpsUpdate(input.resetMouseDelta(), dt, mouseSpeed);
        }
        else
        {
            if (input.isKeyDown(Key::Space)) window.activateCapture();
        }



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

        dt = frameTimer.elapsedSeconds();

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
