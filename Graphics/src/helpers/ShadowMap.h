#pragma once

#include <GL/glew.h>

// Depth-only render target that the scene is drawn into from the sun.
class ShadowMap
{
public:
    ~ShadowMap();

    void Init(int size);
    void BeginRender();
    void EndRender(int viewportWidth, int viewportHeight);
    void Bind(GLuint unit);

private:
    GLuint framebuffer = 0;
    GLuint texture = 0;
    int size = 0;
};
