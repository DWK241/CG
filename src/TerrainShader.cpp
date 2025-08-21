#include "TerrainShader.h"
#include <string>
#include <algorithm>
using namespace std;

TerrainShader::TerrainShader(const std::string& AssetDirectory) : PhongShader(false), Scaling(1,1,1), MixTex(NULL)
{
    std::string VSFile = AssetDirectory + "vsterrain.glsl";
    std::string FSFile = AssetDirectory + "fsterrain.glsl";

    if (!load(VSFile.c_str(), FSFile.c_str()))
    {
        std::cerr << "Shader konnte nicht geladen werden!\n";
        std::cerr << "Vertex-Shader: " << VSFile << "\n";
        std::cerr << "Fragment-Shader: " << FSFile << "\n";
        // ShaderLog hier ausgeben!
        throw std::runtime_error("TerrainShader konnte nicht geladen werden!");
    }

    PhongShader::assignLocations();
    specularColor(Color(0,0,0));
    
    MixTexLoc = getParameterID( "MixTex");
    ScalingLoc = getParameterID( "Scaling");
    LightCountLoc = getParameterID("LightCount");
    LightTypeLoc = getParameterID("LightType");
    LightColorLoc = getParameterID("LightColor");
    LightPositionLoc = getParameterID("LightPosition");
    LightDirectionLoc = getParameterID("LightDirection");
    LightAttenuationLoc = getParameterID("LightAttenuation");
    LightSpotRadiusLoc = getParameterID("LightSpotRadius");

    //TerrainSizeLoc = getParameterID("terrainSize");


    for(int i=0; i<DETAILTEX_COUNT; i++)
    {
        DetailTex[i] =NULL;
        std::string s;
        s += "DetailTex[" + std::to_string(i) + "]";
        DetailTexLoc[i] = getParameterID( s.c_str());
    }

}

/*void TerrainShader::activate(const BaseCamera& Cam) const
{
    PhongShader::activate(Cam);

    int slot=0;
    activateTex(MixTex, MixTexLoc, slot++);

    for(int i=0; i<DETAILTEX_COUNT; i++)
        activateTex(DetailTex[i], DetailTexLoc[i], slot++);
    
    setParameter(ScalingLoc, Scaling);
    //setParameter(TerrainSizeLoc, Size);

}*/
void TerrainShader::activate(const BaseCamera& Cam) const
{
    PhongShader::activate(Cam);

    int slot = 0;
    activateTex(MixTex, MixTexLoc, slot++);

    for (int i = 0; i < DETAILTEX_COUNT; i++)
        activateTex(DetailTex[i], DetailTexLoc[i], slot++);

    setParameter(ScalingLoc, Scaling);

    // -------- Lichtdaten übertragen --------
    const auto& lights = ShaderLightMapper::instance().lights();
    const int maxLights = 14;
    int lightCount = std::min(static_cast<int>(lights.size()), maxLights);
    setParameter(LightCountLoc, lightCount);

    std::vector<int> types(lightCount);
    std::vector<float> positions(lightCount * 3);
    std::vector<float> directions(lightCount * 3);
    std::vector<float> colors(lightCount * 3);
    std::vector<float> attenuations(lightCount * 3);
    std::vector<float> spotRadii(lightCount * 2); // [inner, outer]

    for (int i = 0; i < lightCount; ++i)
    {
        BaseLight* base = lights.at(i);
        types[i] = base->type();

        Vector pos = base->position();
        Vector dir(0, 0, -1); // fallback
        float inner = 0.0f;
        float outer = 1.0f;

        // Lichttyp-spezifische Behandlung
        switch (base->type())
        {
        case BaseLight::POINT:
            // keine Richtung, keine Spot-Radien
            break;

        case BaseLight::DIRECTIONAL:
            dir = static_cast<DirectionalLight*>(base)->direction();
            break;

        case BaseLight::SPOT:
        {
            SpotLight* spot = static_cast<SpotLight*>(base);
            dir = spot->direction();
            inner = spot->innerRadius();
            outer = spot->outerRadius();
        }
        break;
        }

        Color col = base->color();
        Vector att = base->attenuation();

        // Position, Direction, Color, Attenuation, Spot Radius schreiben
        positions[i * 3 + 0] = pos.X;
        positions[i * 3 + 1] = pos.Y;
        positions[i * 3 + 2] = pos.Z;

        directions[i * 3 + 0] = dir.X;
        directions[i * 3 + 1] = dir.Y;
        directions[i * 3 + 2] = dir.Z;

        colors[i * 3 + 0] = col.R;
        colors[i * 3 + 1] = col.G;
        colors[i * 3 + 2] = col.B;

        attenuations[i * 3 + 0] = att.X;
        attenuations[i * 3 + 1] = att.Y;
        attenuations[i * 3 + 2] = att.Z;

        spotRadii[i * 2 + 0] = inner;
        spotRadii[i * 2 + 1] = outer;
    }

    setParameter1iv(LightTypeLoc, types.data(), lightCount);
    setParameter3fv(LightPositionLoc, positions.data(), lightCount);
    setParameter3fv(LightDirectionLoc, directions.data(), lightCount);
    setParameter3fv(LightColorLoc, colors.data(), lightCount);
    setParameter3fv(LightAttenuationLoc, attenuations.data(), lightCount);
    setParameter2fv(LightSpotRadiusLoc, spotRadii.data(), lightCount);
}

void TerrainShader::setParameter1iv(GLint loc, const int* data, int count) const {
    if (loc >= 0) glUniform1iv(loc, count, data);
}

void TerrainShader::setParameter2fv(GLint loc, const float* data, int count) const {
    if (loc >= 0) glUniform2fv(loc, count, data);
}

void TerrainShader::setParameter3fv(GLint loc, const float* data, int count) const {
    if (loc >= 0) glUniform3fv(loc, count, data);
}

void TerrainShader::deactivate() const
{
    PhongShader::deactivate();
    for(int i=DETAILTEX_COUNT-1; i>=0; i--)
        if(DetailTex[i]&&DetailTexLoc[i]>=0) DetailTex[i]->deactivate();
    if(MixTex) MixTex->deactivate();
}

void TerrainShader::activateTex(const Texture* pTex, GLint Loc, int slot) const
{
    if(pTex && Loc>=0)
    {
        pTex->activate(slot);
        setParameter(Loc, slot);
    }
    
}
