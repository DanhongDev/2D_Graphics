#pragma once

#include "camera.hpp"

struct Texture
{
    GLuint id = 0;
    int width = 0, height = 0;

    Texture() = default;
    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;

    ~Texture() { glDeleteTextures(1, &id); }
};

inline void createTexture(Texture& texture, const Image& image)
{
    texture.width = image.width;
    texture.height = image.height;

    // TODO A4.1: DSA create, allocate one mip level (RGB8), upload RGB/UNSIGNED_BYTE pixels.
    // Hint: Use target=GL_TEXTURE_2D, internalformat=GL_RGB8, format=GL_RGB, and type=GL_UNSIGNED_BYTE. Set RGB row alignment with glPixelStorei(GL_UNPACK_ALIGNMENT, ...) and restore the previous state.
    // glCreateTextures / glTextureStorage2D / glTextureSubImage2D.
    // No mipmaps in this assignment; set a non-mipmap minification filter below.

    glCreateTextures(GL_TEXTURE_2D, 1, &texture.id);
    
    glTextureStorage2D(texture.id, 1, GL_RGB8, texture.width, texture.height);

    // 기존 Alignment 저장 (OpenGL의 기본 GL_UNPACK_ALIGNMENT 값은 4)
    GLint pre_Alignment;
    glGetIntegerv(GL_UNPACK_ALIGNMENT, &pre_Alignment);

    // RGB 픽셀 데이터 업로드를 위한 설정
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    glTextureSubImage2D(texture.id, 0, 0, 0, image.width, image.height, GL_RGB, GL_UNSIGNED_BYTE, image.rgb.data());

    // 기존 Aligment 복구
    glPixelStorei(GL_UNPACK_ALIGNMENT, pre_Alignment);
}

inline void textureSettings(const Texture& texture, bool linear, bool repeat)
{
    if (!texture.id) return;

    // TODO A4.2: set min/mag filters and S/T wrap with glTextureParameteri.
    // Hint: Set GL_TEXTURE_MIN_FILTER/MAG_FILTER to GL_NEAREST or GL_LINEAR, and GL_TEXTURE_WRAP_S/T to GL_REPEAT or GL_CLAMP_TO_EDGE.
    // F toggles filtering. V toggles wrapping on the separate checker texture.

    GLint filter = linear ? GL_LINEAR : GL_NEAREST;
    GLint wrap = repeat ? GL_REPEAT : GL_CLAMP_TO_EDGE;

    glTextureParameteri(texture.id, GL_TEXTURE_MIN_FILTER, filter);
    glTextureParameteri(texture.id, GL_TEXTURE_MAG_FILTER, filter);

    glTextureParameteri(texture.id, GL_TEXTURE_WRAP_S, wrap);
    glTextureParameteri(texture.id, GL_TEXTURE_WRAP_T, wrap);
}

inline void createTexturedQuad(Mesh& mesh)
{
    // TODO A4.3: four white vertices with position and UV, six indices; use A1 createMesh.
    // Hint: Use std::vector<Vertex>, std::vector<unsigned>, and createMesh. Vertex field order is x,y,r,g,b,u,v.
    // Bottom vertices have v=1, top vertices v=0 to match the provided PNG loader.
    std::vector<Vertex> verts;
    verts.push_back({ 1.f, 1.f, 1.f, 1.f, 1.f, 1.f, 0.f }); // 우상단
    verts.push_back({ -1.f, 1.f, 1.f, 1.f, 1.f, 0.f, 0.f }); // 좌상단
    verts.push_back({ -1.f, -1.f, 1.f, 1.f, 1.f, 0.f, 1.f }); // 좌하단
    verts.push_back({ 1.f, -1.f, 1.f, 1.f, 1.f, 1.f, 1.f }); // 우하단

    std::vector<unsigned> idxs = { 2,0,1, 2,3,0 };

    createMesh(mesh, verts, idxs);

    if (!mesh.vao) return;

    // TODO A4.4: connect UV attribute location 2 (two floats) to VBO binding 0.
    // Hint: Use glVertexArrayAttribFormat, glVertexArrayAttribBinding, glEnableVertexArrayAttrib, and offsetof(Vertex, u).
    // Existing position/color attributes come from A1 createMesh.

    glVertexArrayAttribFormat(mesh.vao, 2, 2, GL_FLOAT, GL_FALSE, offsetof(Vertex, u));
    glVertexArrayAttribBinding(mesh.vao, 2, 0);
    glEnableVertexArrayAttrib(mesh.vao, 2);
}

struct UvRect
{
    Vec2 offset{0, 0};
    Vec2 scale{1, 1};
};

// Provided: keep LINEAR sampling inside a single atlas tile.
inline UvRect insetTile(UvRect uv, int width, int height)
{
    uv.offset.x += .5f / width;
    uv.offset.y += .5f / height;
    uv.scale.x -= 1.0f / width;
    uv.scale.y -= 1.0f / height;
    return uv;
}

inline UvRect atlasRect(int tile, int columns, int rows, int width, int height)
{
    // TODO A4.5: tile number -> row/column -> UV offset and scale.
    // Hint: Use integer / and % to find the row/column, and floating-point division for UV calculations. Finish with insetTile.
    // Return insetTile(uv, width, height) after computing the tile rectangle.

    // A4.5부터 UV좌표에 관한 이론공부도 해야함

    UvRect uv;

    int row = tile / columns;
    int col = tile % columns;

    uv.scale.x = 1.f / columns;
    uv.scale.y = 1.f / rows;

    uv.offset.x = col * uv.scale.x;
    uv.offset.y = row * uv.scale.y;

    return insetTile(uv, width, height); // Whole atlas until tile selection is implemented.
}

struct Sprite
{
    Object object;
    const Texture* texture = nullptr;
    int tile = 0;
};

inline void drawSprite(const Sprite& sprite, GLuint program, UvRect uv)
{
    if (!sprite.texture || !sprite.texture->id) return;

    // TODO A4.6: bind texture to unit 0, connect sampler, upload textured mode and UV rect.
    // Hint: Use glBindTextureUnit, glGetUniformLocation, glProgramUniform1i (sampler and bool), and glProgramUniform2f (UV). The sampler value is a texture unit number, not a texture ID.
    // Reuse drawObject for model upload and indexed drawing.

    // 1. Texture 객체를 Texture Unit 0번에 연결
    glBindTextureUnit(0, sprite.texture->id);

    // 2. Sampler Uniform에 Texture Unit 번호(0번)를 전달
    GLint location = glGetUniformLocation(program, "uTexture");
    glProgramUniform1i(program, location, 0);

    // 3. Texture 사용 활성화 --> Texture면 Texture만의 Fragment로 아니면 기존의 Fragment로
    location = glGetUniformLocation(program, "uTextured");
    glProgramUniform1i(program, location, GL_TRUE);

    // 4. UV Offset 전달
    location = glGetUniformLocation(program, "uUvOffset");
    glProgramUniform2f(program, location, uv.offset.x, uv.offset.y);

    // 5. UV Scale 전달
    location = glGetUniformLocation(program, "uUvScale");
    glProgramUniform2f(program, location, uv.scale.x, uv.scale.y);

    drawObject(sprite.object, program);
}
