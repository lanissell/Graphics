#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "helpers/Mesh.h"
#include "helpers/Shader.h"
#include "helpers/Texture.h"
#include "Camera.h"
#include "Window.h"

static const int WindowWidth = 800;
static const int WindowHeight = 600;

// Both blocks follow the std140 layout: only mat4 and vec4 members, so no padding is needed.
struct FrameConstants
{
    glm::mat4 viewProjection;
    glm::vec4 cameraPosition;
    glm::vec4 lightDirection;
    glm::vec4 lightColor;
};

struct ObjectConstants
{
    glm::mat4 model;
    glm::mat4 normalMatrix;
    glm::vec4 material;
};

struct CubeInstance
{
    glm::vec3 position;
    glm::vec3 axis;
    float angle;
    float spinSpeed;
};

static const CubeInstance Cubes[] = {
    // position                 // axis                 // angle  // spin
    { {  0.0f, 0.5f,  0.0f },   { 0.0f, 1.0f, 0.0f },     0.0f,     0.0f },
    { {  2.5f, 0.5f, -2.0f },   { 0.0f, 1.0f, 0.0f },    30.0f,     0.0f },
    { { -2.5f, 0.5f, -2.0f },   { 0.0f, 1.0f, 0.0f },    60.0f,     0.0f },
    { { -2.5f, 1.5f, -2.0f },   { 0.0f, 1.0f, 0.0f },    15.0f,     0.0f },
    { {  4.0f, 0.5f,  2.5f },   { 0.0f, 1.0f, 0.0f },    45.0f,     0.0f },
    { { -4.5f, 0.5f,  3.0f },   { 0.0f, 1.0f, 0.0f },    10.0f,     0.0f },
    { {  0.5f, 0.5f, -6.0f },   { 0.0f, 1.0f, 0.0f },    75.0f,     0.0f },
    { {  2.0f, 2.5f,  0.5f },   { 1.0f, 1.0f, 0.0f },     0.0f,    40.0f },
    { { -1.5f, 2.0f,  2.0f },   { 0.0f, 1.0f, 1.0f },    20.0f,   -30.0f },
    { {  0.0f, 3.5f, -3.0f },   { 1.0f, 0.0f, 1.0f },    45.0f,    25.0f }
};

static const glm::vec4 CubeMaterial = glm::vec4(0.6f, 32.0f, 0.0f, 0.0f);
static const glm::vec4 GroundMaterial = glm::vec4(0.1f, 8.0f, 0.0f, 0.0f);

static const GLfloat CubeVertices[] = {
    // position             // normal               // uv
    // front
    -0.5f, -0.5f,  0.5f,    0.0f,  0.0f,  1.0f,    0.0f, 0.0f,
     0.5f, -0.5f,  0.5f,    0.0f,  0.0f,  1.0f,    1.0f, 0.0f,
     0.5f,  0.5f,  0.5f,    0.0f,  0.0f,  1.0f,    1.0f, 1.0f,
    -0.5f,  0.5f,  0.5f,    0.0f,  0.0f,  1.0f,    0.0f, 1.0f,
    // back
     0.5f, -0.5f, -0.5f,    0.0f,  0.0f, -1.0f,    0.0f, 0.0f,
    -0.5f, -0.5f, -0.5f,    0.0f,  0.0f, -1.0f,    1.0f, 0.0f,
    -0.5f,  0.5f, -0.5f,    0.0f,  0.0f, -1.0f,    1.0f, 1.0f,
     0.5f,  0.5f, -0.5f,    0.0f,  0.0f, -1.0f,    0.0f, 1.0f,
    // left
    -0.5f, -0.5f, -0.5f,   -1.0f,  0.0f,  0.0f,    0.0f, 0.0f,
    -0.5f, -0.5f,  0.5f,   -1.0f,  0.0f,  0.0f,    1.0f, 0.0f,
    -0.5f,  0.5f,  0.5f,   -1.0f,  0.0f,  0.0f,    1.0f, 1.0f,
    -0.5f,  0.5f, -0.5f,   -1.0f,  0.0f,  0.0f,    0.0f, 1.0f,
    // right
     0.5f, -0.5f,  0.5f,    1.0f,  0.0f,  0.0f,    0.0f, 0.0f,
     0.5f, -0.5f, -0.5f,    1.0f,  0.0f,  0.0f,    1.0f, 0.0f,
     0.5f,  0.5f, -0.5f,    1.0f,  0.0f,  0.0f,    1.0f, 1.0f,
     0.5f,  0.5f,  0.5f,    1.0f,  0.0f,  0.0f,    0.0f, 1.0f,
    // top
    -0.5f,  0.5f,  0.5f,    0.0f,  1.0f,  0.0f,    0.0f, 0.0f,
     0.5f,  0.5f,  0.5f,    0.0f,  1.0f,  0.0f,    1.0f, 0.0f,
     0.5f,  0.5f, -0.5f,    0.0f,  1.0f,  0.0f,    1.0f, 1.0f,
    -0.5f,  0.5f, -0.5f,    0.0f,  1.0f,  0.0f,    0.0f, 1.0f,
    // bottom
    -0.5f, -0.5f, -0.5f,    0.0f, -1.0f,  0.0f,    0.0f, 0.0f,
     0.5f, -0.5f, -0.5f,    0.0f, -1.0f,  0.0f,    1.0f, 0.0f,
     0.5f, -0.5f,  0.5f,    0.0f, -1.0f,  0.0f,    1.0f, 1.0f,
    -0.5f, -0.5f,  0.5f,    0.0f, -1.0f,  0.0f,    0.0f, 1.0f
};

static const GLuint CubeIndices[] = {
     0,  1,  2,    2,  3,  0,
     4,  5,  6,    6,  7,  4,
     8,  9, 10,   10, 11,  8,
    12, 13, 14,   14, 15, 12,
    16, 17, 18,   18, 19, 16,
    20, 21, 22,   22, 23, 20
};

// A 30 x 30 plane at y = 0, the texture repeats 15 times along each side.
static const GLfloat GroundVertices[] = {
    // position             // normal               // uv
    -15.0f, 0.0f,  15.0f,   0.0f, 1.0f, 0.0f,       0.0f,  0.0f,
     15.0f, 0.0f,  15.0f,   0.0f, 1.0f, 0.0f,      15.0f,  0.0f,
     15.0f, 0.0f, -15.0f,   0.0f, 1.0f, 0.0f,      15.0f, 15.0f,
    -15.0f, 0.0f, -15.0f,   0.0f, 1.0f, 0.0f,       0.0f, 15.0f
};

static const GLuint GroundIndices[] = {
    0, 1, 2,    2, 3, 0
};

static GLuint create_uniform_buffer(GLsizeiptr size, GLuint binding)
{
    GLuint buffer;
    glGenBuffers(1, &buffer);
    glBindBuffer(GL_UNIFORM_BUFFER, buffer);
    glBufferData(GL_UNIFORM_BUFFER, size, nullptr, GL_DYNAMIC_DRAW);
    glBindBuffer(GL_UNIFORM_BUFFER, 0);
    glBindBufferBase(GL_UNIFORM_BUFFER, binding, buffer);
    return buffer;
}

static void update_uniform_buffer(GLuint buffer, GLsizeiptr size, const void* data)
{
    glBindBuffer(GL_UNIFORM_BUFFER, buffer);
    glBufferSubData(GL_UNIFORM_BUFFER, 0, size, data);
    glBindBuffer(GL_UNIFORM_BUFFER, 0);
}

static void draw_object(Mesh& mesh, Texture& texture, GLuint objectBuffer, const glm::mat4& model, const glm::vec4& material)
{
    ObjectConstants constants;
    constants.model = model;
    constants.normalMatrix = glm::transpose(glm::inverse(model));
    constants.material = material;
    update_uniform_buffer(objectBuffer, sizeof(constants), &constants);

    texture.Bind();
    mesh.Draw();
}

int main()
{
    Window window;
    window.Init(WindowWidth, WindowHeight, "Graphics");

    Shader shader;
    shader.Init("resources/shaders/textured.vert", "resources/shaders/textured.frag");
    shader.BindUniformBlock("Frame", 0);
    shader.BindUniformBlock("Object", 1);

    Texture cubeTexture;
    cubeTexture.Init("resources/textures/container.jpg");
    Texture groundTexture;
    groundTexture.Init("resources/textures/ground.png");

    Mesh cube;
    cube.Init(CubeVertices, sizeof(CubeVertices), CubeIndices, sizeof(CubeIndices));
    Mesh ground;
    ground.Init(GroundVertices, sizeof(GroundVertices), GroundIndices, sizeof(GroundIndices));

    GLuint frameBuffer = create_uniform_buffer(sizeof(FrameConstants), 0);
    GLuint objectBuffer = create_uniform_buffer(sizeof(ObjectConstants), 1);

    Camera camera;
    camera.Init(glm::vec3(0.0f, 3.0f, 9.0f), -90.0f, -15.0f, static_cast<float>(WindowWidth) / WindowHeight);

    FrameConstants frame;
    frame.lightDirection = glm::vec4(glm::normalize(glm::vec3(-0.5f, -1.0f, -0.3f)), 0.0f);
    frame.lightColor = glm::vec4(1.0f, 0.95f, 0.85f, 0.2f);

    glEnable(GL_DEPTH_TEST);

    float lastTime = static_cast<float>(glfwGetTime());
    while (!window.ShouldClose())
    {
        window.PollEvents();

        float time = static_cast<float>(glfwGetTime());
        float deltaTime = time - lastTime;
        lastTime = time;

        camera.Update(window, deltaTime);

        frame.viewProjection = camera.GetProjection() * camera.GetView();
        frame.cameraPosition = glm::vec4(camera.GetPosition(), 1.0f);
        update_uniform_buffer(frameBuffer, sizeof(frame), &frame);

        glClearColor(0.55f, 0.75f, 0.95f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        shader.Use();

        draw_object(ground, groundTexture, objectBuffer, glm::mat4(1.0f), GroundMaterial);

        for (const CubeInstance& instance : Cubes)
        {
            float angle = instance.angle + instance.spinSpeed * time;
            glm::mat4 model = glm::translate(glm::mat4(1.0f), instance.position);
            model = glm::rotate(model, glm::radians(angle), glm::normalize(instance.axis));
            draw_object(cube, cubeTexture, objectBuffer, model, CubeMaterial);
        }

        window.SwapBuffers();
    }

    glDeleteBuffers(1, &frameBuffer);
    glDeleteBuffers(1, &objectBuffer);
    return 0;
}
