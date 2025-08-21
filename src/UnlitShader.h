// UnlitShader.h
#pragma once

#include "BaseShader.h"
#include "Texture.h"

#ifdef WIN32
#define ASSET_DIRECTORY "../../assets/"
#else
#define ASSET_DIRECTORY "../assets/"
#endif

// Vertex-Shader: Position transformiert, Texcoords weitergereicht
static const char* UnlitVS =
R"(#version 400
 layout(location=0) in vec4 VertexPos;
 layout(location=2) in vec2 VertexTexcoord;
 out vec2 Texcoord;
 uniform mat4 ModelMat;
 uniform mat4 ModelViewProjMat;
 void main() {
     Texcoord = VertexTexcoord;
     gl_Position = ModelViewProjMat * VertexPos;
 })";

// Fragment-Shader: nur Textur sample, kein Lighting
static const char* UnlitFS =
R"(#version 400
 in vec2 Texcoord;
 uniform sampler2D DiffuseTexture;
 out vec4 FragColor;
 void main() {
     vec4 col = texture(DiffuseTexture, Texcoord);
     if (col.a < 0.01) discard; // optional Alpha-Test
     FragColor = col;
 })";

class UnlitShader : public BaseShader {
public:
    UnlitShader(bool loadStatic = true);
    void diffuseTexture(const Texture* pTex);
    virtual void activate(const BaseCamera& Cam) const override;

protected:
    void assignLocations();

private:
    const Texture* DiffuseTexture = nullptr;

    GLint ModelMatLoc = -1;
    GLint ModelViewProjLoc = -1;
    GLint DiffuseTexLoc = -1;
};
