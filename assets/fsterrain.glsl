#version 400

uniform vec3 EyePos;
uniform vec3 DiffuseColor;
uniform vec3 SpecularColor;
uniform vec3 AmbientColor;
uniform float SpecularExp;

uniform sampler2D MixTex;
uniform sampler2D DetailTex[4];
uniform vec3 Scaling;

uniform int LightCount;
uniform int LightType[14];         // 0 = Directional, 1 = Point, 2 = Spot
uniform vec3 LightColor[14];
uniform vec3 LightPosition[14];
uniform vec3 LightDirection[14];
uniform vec3 LightAttenuation[14];
uniform vec2 LightSpotRadius[14];

uniform int k = 100;

in vec3 Position;
in vec3 Normal;
in vec2 Texcoord;
out vec4 FragColor;

float sat(float a) { return clamp(a, 0.0, 1.0); }

void main()
{
    vec3 N = normalize(Normal);
    vec3 V = normalize(EyePos - Position);

    vec3 lighting = AmbientColor;

    for (int i = 0; i < LightCount; ++i) {
        vec3 L;
        float attenuation = 1.0;

        if (LightType[i] == 0) { // Directional
            L = normalize(-LightDirection[i]);
        } else if (LightType[i] == 1) { // Point
            vec3 toLight = LightPosition[i] - Position;
            float dist = length(toLight);
            L = normalize(toLight);
            attenuation = 1.0 / (LightAttenuation[i].x + LightAttenuation[i].y * dist + LightAttenuation[i].z * dist * dist);
        } else if (LightType[i] == 2) { // Spot
            vec3 toLight = LightPosition[i] - Position;
            float dist = length(toLight);
            L = normalize(toLight);
            float theta = dot(normalize(-LightDirection[i]), L);
            float epsilon = LightSpotRadius[i].x - LightSpotRadius[i].y;
            float intensity = clamp((theta - LightSpotRadius[i].y) / epsilon, 0.0, 1.0);
            attenuation = intensity / (LightAttenuation[i].x + LightAttenuation[i].y * dist + LightAttenuation[i].z * dist * dist);
        }

        vec3 R = reflect(-L, N);
        float diff = sat(dot(N, L));
        float spec = pow(sat(dot(R, V)), SpecularExp);

        vec3 diffuse = DiffuseColor * diff;
        vec3 specular = SpecularColor * spec;

        lighting += LightColor[i] * (diffuse + specular) * attenuation;
    }

    // Texturen laden
    vec4 Texel_Mixtextur     = texture(MixTex, Texcoord);
    vec4 Texel_Rasentextur   = texture(DetailTex[0], Texcoord * k);
    vec4 Texel_Steintextur   = texture(DetailTex[1], Texcoord * k);
    vec4 Texel_Sandtextur    = texture(DetailTex[2], Texcoord * k);
    vec4 Texel_Schneetextur  = texture(DetailTex[3], Texcoord * k);

    vec4 Texel_SchneeRasentextur = mix(Texel_Rasentextur, Texel_Schneetextur, Texel_Mixtextur.r);
    vec4 Texel_SchneeSteintextur = mix(Texel_Schneetextur, Texel_Steintextur, Texel_Mixtextur.r);

    float h = Position.y;

    float t_sand_to_grass     = smoothstep(0.0, 3.0, h);
    float t_grass_to_rock     = smoothstep(3.0, 11.0, h);
    float t_rock_to_snowgrass = smoothstep(11.0, 17.0, h);
    float t_snow_to_rock      = smoothstep(17.0, Scaling.y, h);

    vec4 sandGrassBlend     = mix(Texel_Sandtextur, Texel_Rasentextur, t_sand_to_grass);
    vec4 grassRockBlend     = mix(Texel_Rasentextur, Texel_Steintextur, t_grass_to_rock);
    vec4 rockSnowGrassBlend = mix(Texel_Steintextur, Texel_SchneeRasentextur, t_rock_to_snowgrass);
    vec4 snowRockBlend      = mix(Texel_Schneetextur, Texel_Steintextur, t_snow_to_rock);

    vec4 Texel;
    if (h < 3.0) {
        Texel = sandGrassBlend;
    } else if (h < 11.0) {
        Texel = grassRockBlend;
    } else if (h < 17.0) {
        Texel = rockSnowGrassBlend;
    } else if (h < Scaling.y) {
        Texel = snowRockBlend;
    } else {
        Texel = mix(Texel_Rasentextur, Texel_Steintextur, Texel_Mixtextur.r);
    }

    FragColor = vec4(lighting, 1.0) * Texel;
}
