#ifndef TerrainShader_hpp
#define TerrainShader_hpp

#include <stdio.h>
#include <assert.h>
#include "PhongShader.h"


class TerrainShader : public PhongShader
{
public:
    enum {
        DETAILTEX0=0,
        DETAILTEX1,
        DETAILTEX2,
        DETAILTEX3,
        DETAILTEX_COUNT
    };
    
    TerrainShader(const std::string& AssetDirectory);
    virtual ~TerrainShader() {}
    virtual void activate(const BaseCamera& Cam) const;
    virtual void deactivate() const;
    
    const Texture* detailTex(unsigned int idx) const { assert(idx<DETAILTEX_COUNT); return DetailTex[idx]; }
    const Texture* mixTex() const { return MixTex; }

    void detailTex(unsigned int idx, const Texture* pTex) { assert(idx<DETAILTEX_COUNT); DetailTex[idx] = pTex; }
    void mixTex(const Texture* pTex) { MixTex = pTex; }

    void scaling(const Vector& s) { Scaling = s; }
    const Vector& scaling() const { return Scaling; }

    void setParameter1iv(GLint loc, const int* data, int count) const;
    void setParameter2fv(GLint loc, const float* data, int count) const;
    void setParameter3fv(GLint loc, const float* data, int count) const;

private:
    void activateTex(const Texture* pTex, GLint Loc, int slot) const;

    const Texture* MixTex;
    const Texture* DetailTex[DETAILTEX_COUNT];
    Vector Scaling;
    //Vector Size;
    // shader locations
    GLint MixTexLoc;
    GLint DetailTexLoc[DETAILTEX_COUNT];
    GLint ScalingLoc;
    GLint LightCountLoc;
    GLint LightTypeLoc;
    GLint LightColorLoc;
    GLint LightPositionLoc;
    GLint LightDirectionLoc;
    GLint LightAttenuationLoc;
    GLint LightSpotRadiusLoc;
    //GLint TerrainSizeLoc;
};

#endif /* TerrainShader_hpp */
