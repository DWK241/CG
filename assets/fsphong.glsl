#version 400

in vec3 Position;
in vec3 Normal;
in vec2 Texcoord;

out vec4 FragColor;

uniform vec3 EyePos;
uniform vec3 DiffuseColor;
uniform vec3 SpecularColor;
uniform vec3 AmbientColor;
uniform float SpecularExp;
uniform sampler2D DiffuseTexture;

const int MAX_LIGHTS = 14;

uniform int LightCount;
uniform int LightType[MAX_LIGHTS];
uniform vec3 LightColor[MAX_LIGHTS];
uniform vec3 LightPosition[MAX_LIGHTS];
uniform vec3 LightDirection[MAX_LIGHTS];
uniform vec3 LightAttenuation[MAX_LIGHTS];
uniform vec2 LightSpotRadius[MAX_LIGHTS]; // x = inner, y = outer

float sat(float a) {
    return clamp(a, 0.0, 1.0);
}

void main()
{
    vec4 DiffTex = texture(DiffuseTexture, Texcoord);
    if (DiffTex.a < 0.3f) discard;

    vec3 N = normalize(Normal);
    vec3 E = normalize(EyePos - Position);
    vec3 Farbe = vec3(0.0);

    for (int i = 0; i < LightCount; ++i)
    {
        vec3 L;
        float intensity = 1.0;

        vec3 dist = LightPosition[i] - Position;
        float distLength = length(dist);

        // Lichttyp behandeln
        switch (LightType[i]) {
            case 0: // Point
                intensity = intensity / (LightAttenuation[i].x +
                                         LightAttenuation[i].y * distLength +
                                         LightAttenuation[i].z * distLength * distLength);
                L = normalize(dist);
                break;

            case 1: // Directional
                L = normalize(-LightDirection[i]);
                break;

            case 2: // Spot
                intensity = intensity / (LightAttenuation[i].x +
                                         LightAttenuation[i].y * distLength +
                                         LightAttenuation[i].z * distLength * distLength);
                L = normalize(dist);
                float theta = acos(dot(normalize(L), normalize(-LightDirection[i])));
                float spotFactor = 1.0 - sat((theta - LightSpotRadius[i].x) / (LightSpotRadius[i].y - LightSpotRadius[i].x));
                intensity *= spotFactor;
                break;
        }

        vec3 H = normalize(E + L);
        vec3 lFarbe = LightColor[i] * intensity;

        vec3 DiffuseComponent = lFarbe * DiffuseColor * sat(dot(N, L));
        vec3 SpecularComponent = lFarbe * SpecularColor * pow(sat(dot(H, N)), SpecularExp);

        Farbe += DiffuseComponent * DiffTex.rgb + SpecularComponent;
    }

    FragColor = vec4(Farbe + AmbientColor * DiffTex.rgb, DiffTex.a);
}
