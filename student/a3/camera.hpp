#pragma once

#include "objects.hpp"
#include <algorithm>

struct Camera
{
    Vec2 position{};
    float angle = 0;
    float height = 6;
};

inline Mat3 viewMatrix(const Camera& c)
{
    // TODO A3.1: inverse camera pose; inverse rotation after inverse translation.
    // Hint: Reuse A2 rotation, translation, and Mat3 multiplication to construct the inverse camera transform.
    Mat3 inverse_T = translation(-c.position.x, -c.position.y);
    Mat3 inverse_R = rotation(-c.angle); // R의 역행렬(전치행렬)은 반대 방향으로 회전하는 것과 같다.

    return inverse_R * inverse_T;
}

inline Mat3 cameraToClipSpace(const Camera& c, float aspect)
{
    // TODO A3.2: map the visible camera rectangle to clip-space xy in [-1, 1] with w = 1.
    // Hint: Reuse A2 scaling. Map each camera half-extent to 1 in NDC.
    float width = c.height * aspect;

    return scaling(2.f/width, 2.f/c.height);
}

inline void updateCamera(Camera& c, const App& app)
{
    // TODO A3.3: arrows pan, U/J rotate, =/- zoom, C resets; clamp height to [2, 20].
    // Hint: Use app.down, app.pressed, and app.dt. Limit height with std::clamp or std::min/std::max.
    // Pan in world axes. Camera motion does not edit Object positions.
    const float move_speed = 2.f;
    const float rotate_speed = 1.f;
    const float zoom_speed = 2.f;

    // arrows pan
    if (app.down(GLFW_KEY_UP)) c.position.y += move_speed * app.dt;
    if (app.down(GLFW_KEY_DOWN)) c.position.y -= move_speed * app.dt;
    if (app.down(GLFW_KEY_RIGHT)) c.position.x += move_speed * app.dt;
    if (app.down(GLFW_KEY_LEFT)) c.position.x -= move_speed * app.dt;

    // Rotate
    if (app.down(GLFW_KEY_U)) c.angle += rotate_speed * app.dt;
    if (app.down(GLFW_KEY_J)) c.angle -= rotate_speed * app.dt;

    // Zoom
    if (app.down(GLFW_KEY_EQUAL)) c.height -= zoom_speed * app.dt;
    if (app.down(GLFW_KEY_MINUS)) c.height += zoom_speed * app.dt;
    c.height = std::max(c.height, 2.f);
    c.height = std::min(c.height, 20.f);

    // Reset
    if (app.pressed(GLFW_KEY_C))
    {
        c = Camera();
    }
}

inline std::vector<Object> makeWorld(const Mesh& mesh)
{
    // TODO A3.4: place houses both inside and outside the initial camera view.
    // Hint: Use std::vector<Object> with a shared mesh pointer. Determine the visible region from the initial camera height and aspect ratio.
    return makeObjects(mesh);
}

inline void uploadCamera(GLuint program, const Camera& c, int width, int height)
{
    if (width <= 0 || height <= 0) return;

    // TODO A3.5: compute aspect from framebuffer pixels;
    // Hint: Use viewMatrix, cameraToClipSpace, glGetUniformLocation, and glProgramUniformMatrix3fv. Use floating-point division for aspect and GL_FALSE for transpose.
    // upload uView and uCameraToClipSpace.
    // Matrices are column-major.

    GLint location = glGetUniformLocation(program, "uView");
    glProgramUniformMatrix3fv(program, location, 1, GL_FALSE, viewMatrix(c).m.data());

    float aspect = width / (float)height;
    location = glGetUniformLocation(program, "uCameraToClipSpace");
    glProgramUniformMatrix3fv(program, location, 1, GL_FALSE, cameraToClipSpace(c, aspect).m.data());
}
