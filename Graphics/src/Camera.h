#pragma once

#include <glm/glm.hpp>

#include "Window.h"

class Camera
{
public:
    void Init(glm::vec3 position, float yaw, float pitch, float aspect);
    void Update(Window& window, float deltaTime);

    glm::mat4 GetView() const;
    glm::mat4 GetProjection() const;
    glm::vec3 GetPosition() const;

private:
    glm::vec3 GetFront() const;

    glm::vec3 position = glm::vec3(0.0f);
    float yaw = -90.0f;
    float pitch = 0.0f;
    float aspect = 1.0f;

    double lastCursorX = 0.0;
    double lastCursorY = 0.0;
    bool hasCursor = false;
};
