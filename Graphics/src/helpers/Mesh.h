#pragma once

#include <GL/glew.h>

// Vertex layout: position (3 floats), normal (3 floats), uv (2 floats).
class Mesh
{
public:
    ~Mesh();

    void Init(const GLfloat* vertices, GLsizeiptr verticesSize, const GLuint* indices, GLsizeiptr indicesSize);
    void Draw();

private:
    GLuint vao = 0;
    GLuint vbo = 0;
    GLuint ebo = 0;
    GLsizei indexCount = 0;
};
