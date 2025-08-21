// UnlitShader.cpp
#include "UnlitShader.h"
#include <stdexcept>

UnlitShader::UnlitShader(bool loadStatic)
    : DiffuseTexture(Texture::defaultTex())
{
    if (!loadStatic) return;

    ShaderProgram = createShaderProgram(UnlitVS, UnlitFS);
    if (ShaderProgram == 0)
        throw std::runtime_error("UnlitShader: Kompilierung fehlgeschlagen");

    assignLocations();
}

void UnlitShader::assignLocations() {
    ModelMatLoc = glGetUniformLocation(ShaderProgram, "ModelMat");
    ModelViewProjLoc = glGetUniformLocation(ShaderProgram, "ModelViewProjMat");
    DiffuseTexLoc = glGetUniformLocation(ShaderProgram, "DiffuseTexture");
}

void UnlitShader::diffuseTexture(const Texture* pTex) {
    DiffuseTexture = pTex ? pTex : Texture::defaultTex();
}

void UnlitShader::activate(const BaseCamera& Cam) const {
    BaseShader::activate(Cam);

    glUniformMatrix4fv(ModelMatLoc, 1, GL_FALSE, modelTransform().m);
    Matrix mvp = Cam.getProjectionMatrix() * Cam.getViewMatrix() * modelTransform();
    glUniformMatrix4fv(ModelViewProjLoc, 1, GL_FALSE, mvp.m);

    int slot = 0;
    DiffuseTexture->activate(slot);
    glUniform1i(DiffuseTexLoc, slot);
}
