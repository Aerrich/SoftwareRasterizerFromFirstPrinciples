//
// Created by erikz on 13.11.2026.
//

#pragma once

#include "Math.hh"
namespace SR
{
    class Camera {

    public:

        Camera(Vec3<float> position, Vec3<float> lookAt, Vec3<float> up);
        Camera(Vec3<float> position, Vec3<float> lookAt, Vec3<float> up, float fov, float nearPlane, float farPlane);

        Vec3<float> getLookAt();
        Vec3<float> getUp();
        Vec3<float> getRight();

        Mat4<float> getViewMatrix();
        Mat4<float> getProjectionMatrix(float aspect);

        float getNearPlane();
        float getFarPlane();

        void move(Vec3<float> direction, float dT, float speed);

        void fpsUpdate(Vec2<long> delta, float elapsedTime, float speed);

    private:

        Vec3<float> position;
        Vec3<float> lookAt;
        Vec3<float> up;

        float fov;
        float nearPlane;
        float farPlane;



    };
}