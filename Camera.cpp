//
// Created by erikz on 13.11.2026.
//
#include "Camera.hh"

namespace SR
{
    Camera::Camera(Vec3<float> position, Vec3<float> lookAt, Vec3<float> up, float fov, float nearPlane, float farPlane)
    :position(position), lookAt(lookAt), up(up), nearPlane(nearPlane), farPlane(farPlane), fov(fov)
    {

    }

    Vec3<float> Camera::getLookAt()
    {
        return lookAt;
    }

    Vec3<float> Camera::getUp()
    {
        return up;
    }

    Vec3<float> Camera::getRight()
    {
        return up % lookAt;
    }

    Camera::Camera(Vec3<float> position, Vec3<float> lookAt, Vec3<float> up)
    :position(position), lookAt(lookAt), up(up){

        fov = 1.55f;
        nearPlane = 1.0f;
        farPlane = 10.0f;

    }




    Mat4<float> Camera::getViewMatrix() {

        Vec3<float> cross = up % lookAt;

        Mat4<float> rotation{
            {
                {cross.x, cross.y, cross.z, 0},
                {up.x, up.y, up.z, 0},
                {lookAt.x, lookAt.y, lookAt.z, 0},
                {0, 0, 0, 1}
            }
        };

        Mat4<float> translation{
            {
                {1, 0, 0, -position.x},
                {0, 1, 0, -position.y},
                {0, 0, 1, -position.z},
                {0, 0, 0, 1}
            }
        };

        return rotation * translation;

    }

    Mat4<float> Camera::getProjectionMatrix(float aspect) {

        return Mat4<float>{
            {
                {fov / aspect, 0, 0, 0},
                {0, fov, 0, 0},
                {0, 0, (farPlane / (farPlane - nearPlane)), -(farPlane * nearPlane) / (farPlane - nearPlane)},
                {0, 0, 1, 0}
            }
        };
    }

    float Camera::getFarPlane() {
        return farPlane;
    }

    void Camera::move(Vec3<float> direction, float dT,float speed) {

        position = position + direction * dT * speed;

    }

    Mat3<float> rotationAroundAxis(float angle, Vec3<float> axis)
    {

        float cosA = std::cos(angle);
        float sinA = std::sin(angle);

        Mat3<float> rotation{
            {
                {cosA + axis.x * axis.x * (1 - cosA), axis.x * axis.y * (1 - cosA) - axis.z * sinA, axis.x * axis.z * (1 - cosA) + axis.y * sinA},
                {axis.x * axis.y * (1 - cosA) + axis.z * sinA, cosA + axis.y * axis.y * (1 - cosA), axis.y * axis.z * (1 - cosA) - axis.x * sinA},
                {axis.x * axis.z * (1 - cosA) - axis.y * sinA, axis.y * axis.z * (1 - cosA) + axis.x * sinA, cosA + axis.z * axis.z * (1 - cosA)}
            }
        };

        return rotation;

    }

    void Camera::fpsUpdate(Vec2<long> delta, float elapsedTime, float speed)
    {

        //save comp time if mouse didn't move
        if (delta.x == 0 && delta.y == 0) return;


        Vec3<float> worldUp{0, 1, 0};
        float angleX = static_cast<float>(delta.x) * PI * elapsedTime * speed;
        float angleY = static_cast<float>(delta.y) * PI * elapsedTime * speed;


        //recalculate lookAt
        lookAt = (rotationAroundAxis(angleX, worldUp) * lookAt).normalize();
        Vec3<float> right = (worldUp % lookAt).normalize();
        Vec3<float> nextLookAt = (rotationAroundAxis(angleY, right) * lookAt).normalize();
        //prevent gimbal lock
        if (std::abs(nextLookAt.y) < 0.999f) {
            lookAt = nextLookAt;
        }

        //recalculate up
        right = (worldUp % lookAt).normalize();
        up = (lookAt % right).normalize();


    }

    float Camera::getNearPlane() {
        return nearPlane;
    }
}