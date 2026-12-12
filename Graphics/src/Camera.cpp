#include "Camera.h"

#include <cmath>

#include <glm/gtc/matrix_transform.hpp>

static const glm::vec3 WorldUp = glm::vec3(0.0f, 1.0f, 0.0f);
static const float MoveSpeed = 4.0f;
static const float FastMoveMultiplier = 3.0f;
static const float MouseSensitivity = 0.1f;
static const float MaxPitch = 89.0f;
static const float FieldOfView = 45.0f;
static const float NearPlane = 0.1f;
static const float FarPlane = 100.0f;

void Camera::Init(glm::vec3 position, float yaw, float pitch, float aspect)
{
    this->position = position;
    this->yaw = yaw;
    this->pitch = pitch;
    this->aspect = aspect;
}

void Camera::Update(Window& window, float deltaTime)
{
    double cursorX, cursorY;
    window.GetCursorPosition(cursorX, cursorY);
    if (hasCursor)
    {
        yaw += static_cast<float>(cursorX - lastCursorX) * MouseSensitivity;
        pitch -= static_cast<float>(cursorY - lastCursorY) * MouseSensitivity;
        pitch = glm::clamp(pitch, -MaxPitch, MaxPitch);
    }
    lastCursorX = cursorX;
    lastCursorY = cursorY;
    hasCursor = true;

    glm::vec3 front = GetFront();
    glm::vec3 right = glm::normalize(glm::cross(front, WorldUp));

    glm::vec3 direction = glm::vec3(0.0f);
    if (window.IsKeyDown(GLFW_KEY_W)) direction += front;
    if (window.IsKeyDown(GLFW_KEY_S)) direction -= front;
    if (window.IsKeyDown(GLFW_KEY_D)) direction += right;
    if (window.IsKeyDown(GLFW_KEY_A)) direction -= right;
    if (window.IsKeyDown(GLFW_KEY_E)) direction += WorldUp;
    if (window.IsKeyDown(GLFW_KEY_Q)) direction -= WorldUp;

    if (glm::length(direction) > 0.0f)
    {
        float speed = window.IsKeyDown(GLFW_KEY_LEFT_SHIFT) ? MoveSpeed * FastMoveMultiplier : MoveSpeed;
        position += glm::normalize(direction) * speed * deltaTime;
    }
}

glm::mat4 Camera::GetView() const
{
    return glm::lookAt(position, position + GetFront(), WorldUp);
}

glm::mat4 Camera::GetProjection() const
{
    return glm::perspective(glm::radians(FieldOfView), aspect, NearPlane, FarPlane);
}

glm::vec3 Camera::GetPosition() const
{
    return position;
}

glm::vec3 Camera::GetFront() const
{
    glm::vec3 front;
    front.x = std::cos(glm::radians(yaw)) * std::cos(glm::radians(pitch));
    front.y = std::sin(glm::radians(pitch));
    front.z = std::sin(glm::radians(yaw)) * std::cos(glm::radians(pitch));
    return glm::normalize(front);
}
