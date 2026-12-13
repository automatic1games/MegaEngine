#version 460 core

out vec4 FragColor;

struct DirectionalLight {
    vec3 direction;
    vec3 color;
    float intensity;
}; 

struct PointLight {
    vec3 position;
    vec4 color;
    float intensity;
    float constant;
    float linear;
    float quadratic;
}; 

struct SpotLight {
    vec3 position;
    vec3 direction;
    float cutOff;
    float outerCutOff;
    vec4 color;
    float intensity;
    float constant;
    float linear;
    float quadratic;
};

struct PostProcessSettings {
    float gamma;
    bool enableSSAO;
};

#define MAX_POINT_LIGHTS 32
#define MAX_SPOT_LIGHTS 32
uniform int u_NumberOfPointLights;
uniform int u_NumberOfSpotLights;
in vec2 TexCoords;

uniform sampler2D u_gPosition;
uniform sampler2D u_gNormalMetallic;
uniform sampler2D u_gAlbedoRough;
uniform sampler2D u_gAmbientOcclusion;
uniform sampler2D u_SSAO;

uniform samplerCube u_IrradianceMap;
uniform bool u_HasIrradianceMap;

uniform DirectionalLight u_DirectionalLight; 
uniform PointLight u_PointLights[MAX_POINT_LIGHTS];
uniform SpotLight u_SpotLights[MAX_SPOT_LIGHTS];
uniform vec3 u_ViewPos;
uniform PostProcessSettings u_PostProcessSettings;

const float PI = 3.14159265359;

layout (std140, binding = 0) uniform ShadowUniformBlock
{
    mat4 LighSpaceMatrices[16];
};

uniform float u_CascadePlaneDistances[16];
uniform int u_CascadeCount;
uniform sampler2DArrayShadow u_ShadowMap;
uniform mat4 u_View;
uniform float u_ShadowWorldTexelSize[16];
uniform float u_ShadowDepthRange[16];

const float CASCADE_BLEND_FRACTION = 0.10;
const float SHADOW_CONSTANT_BIAS = 0.5;
const float SHADOW_SLOPE_BIAS = 1.0;

float SampleShadowPCF5x5(int layer, vec2 uv, float referenceDepth,
                         vec2 resolution)
{
    vec2 texel = uv * resolution - 0.5;
    vec2 base = floor(texel);
    vec2 f = texel - base;
    vec2 baseUV = (base + 0.5) / resolution;
    vec2 texelSize = 1.0 / resolution;

    vec2 w0 = 4.0 - 3.0 * f;
    vec2 w1 = vec2(7.0);
    vec2 w2 = 1.0 + 3.0 * f;

    vec2 o0 = -2.0 + (3.0 - 2.0 * f) / w0;
    vec2 o1 = (3.0 + f) / w1;
    vec2 o2 = 2.0 + f / w2;

    vec3 wx = vec3(w0.x, w1.x, w2.x);
    vec3 wy = vec3(w0.y, w1.y, w2.y);
    vec3 ox = vec3(o0.x, o1.x, o2.x);
    vec3 oy = vec3(o0.y, o1.y, o2.y);

    float visibility = 0.0;
    for (int y = 0; y < 3; ++y)
    {
        for (int x = 0; x < 3; ++x)
        {
            vec2 sampleUV = baseUV + vec2(ox[x], oy[y]) * texelSize;
            visibility += wx[x] * wy[y] * texture(u_ShadowMap, vec4(sampleUV, float(layer), referenceDepth));
        }
    }
    return visibility / 144.0;
}

float SampleShadowCascade(int layer, vec3 N, vec3 L, vec3 worldPos)
{   
    mat4 lightMatrix = LighSpaceMatrices[layer];
    vec4 clip = lightMatrix * vec4(worldPos, 1.0);
    vec3 p = clip.xyz / clip.w;
    p.xy = p.xy * 0.5 + 0.5;
    if (any(lessThan(p, vec3(0.0))) || any(greaterThan(p, vec3(1.0))))
        return 0.0;

    vec2 resolution = vec2(textureSize(u_ShadowMap, 0).xy);
    vec3 rowX = vec3(lightMatrix[0][0], lightMatrix[1][0], lightMatrix[2][0]);
    vec3 rowZ = vec3(lightMatrix[0][2], lightMatrix[1][2], lightMatrix[2][2]);
    float scaleX = length(rowX);
    float scaleZ = length(rowZ);
    float worldTexelSize = scaleX > 0.0 ? 2.0 / (scaleX * resolution.x) : u_ShadowWorldTexelSize[layer];
    float depthRange = scaleZ > 0.0 ? 1.0 / scaleZ : u_ShadowDepthRange[layer];

    float NdotL = clamp(dot(N, L), 0.0, 1.0);
    float sinTheta = sqrt(max(1.0 - NdotL * NdotL, 0.0));
    float tanTheta = min(sinTheta / max(NdotL, 0.1), 4.0);
    float worldBias = worldTexelSize * (SHADOW_CONSTANT_BIAS + SHADOW_SLOPE_BIAS * tanTheta);
    float bias = worldBias / max(depthRange, 0.0001);
    float referenceDepth = clamp(p.z + bias, 0.0, 1.0);

    return 1.0 - SampleShadowPCF5x5(layer, p.xy, referenceDepth, resolution);
}

float CalculateShadow(vec3 lightDirection, vec3 normal, vec3 fragPosWorldSpace)
{
    int cascadeCount = clamp(u_CascadeCount, 0, min(textureSize(u_ShadowMap, 0).z, 16));
    if (cascadeCount == 0 || dot(lightDirection, lightDirection) < 1e-8)
        return 0.0;

    float viewDepth = abs((u_View * vec4(fragPosWorldSpace, 1.0)).z);
    if (viewDepth >= u_CascadePlaneDistances[cascadeCount - 1])
        return 0.0;

    int layer = cascadeCount - 1;
    for (int i = 0; i < cascadeCount - 1; ++i)
    {
        if (viewDepth < u_CascadePlaneDistances[i])
        {
            layer = i;
            break;
        }
    }

    vec3 N = normalize(normal);
    vec3 L = normalize(-lightDirection);
    if (dot(N, L) <= 0.0)
        return 0.0;

    float shadow = SampleShadowCascade(layer, N, L, fragPosWorldSpace);
    float splitStart = layer > 0 ? u_CascadePlaneDistances[layer - 1] : 0.0;
    float splitEnd = u_CascadePlaneDistances[layer];
    float blendStart = splitEnd - (splitEnd - splitStart) * CASCADE_BLEND_FRACTION;
    if (viewDepth > blendStart)
    {
        float blend = smoothstep(blendStart, splitEnd, viewDepth);
        if (layer + 1 < cascadeCount)
        {
            float nextShadow = SampleShadowCascade(layer + 1, N, L, fragPosWorldSpace);
            shadow = mix(shadow, nextShadow, blend);
        }
        else
        {
            shadow *= 1.0 - blend;
        }
    }
    return shadow;
}

float DistributionGGX(vec3 N, vec3 H, float roughness)
{
    float a = roughness * roughness;
    float a2 = a * a;
    float NdotH = max(dot(N, H), 0.0);
    float NdotH2 = NdotH * NdotH;
    float nom = a2;
    float denom = (NdotH2 * (a2 - 1.0) + 1.0);
    denom = PI * denom * denom;
    return nom / denom;
}

float GeometrySchlickGGX(float NdotV, float roughness)
{
    float r = (roughness + 1.0);
    float k = (r * r) / 8.0;
    float nom = NdotV;
    float denom = NdotV * (1.0 - k) + k;
    return nom / denom;
}

float GeometrySmith(vec3 N, vec3 V, vec3 L, float roughness)
{
    float NdotV = max(dot(N, V), 0.0);
    float NdotL = max(dot(N, L), 0.0);
    float ggx2 = GeometrySchlickGGX(NdotV, roughness);
    float ggx1 = GeometrySchlickGGX(NdotL, roughness);
    return ggx1 * ggx2;
}

vec3 FresnelSchlick(float cosTheta, vec3 F0)
{
    return F0 + (1.0 - F0) * pow(clamp(1.0 - cosTheta, 0.0, 1.0), 5.0);
}

vec3 FresnelSchlickRoughness(float cosTheta, vec3 F0, float roughness)
{
    return F0 + (max(vec3(1.0 - roughness), F0) - F0) * pow(1.0 - cosTheta, 5.0);
}

vec3 CalculateDiffuseIBL(vec3 normal, vec3 viewDir, vec3 albedo, float roughness, float metallic, float ao)
{
    vec3 N = normalize(normal);
    vec3 V = normalize(viewDir);

    vec3 F0 = mix(vec3(0.04), albedo, metallic);

    float NdotV = max(dot(N, V), 0.0);

    vec3 kS = FresnelSchlickRoughness(NdotV, F0, roughness);
    vec3 kD = (vec3(1.0) - kS) * (1.0 - metallic);

    vec3 irradiance = u_HasIrradianceMap ? texture(u_IrradianceMap, N).rgb : vec3(0.03);
    vec3 diffuse = irradiance * albedo;
    return kD * diffuse * ao;
}

vec3 CookTorranceDirectional(vec3 N, vec3 V, vec3 lightDir, vec3 radiance, vec3 albedo, float metallic, float roughness)
{
    vec3 L = normalize(lightDir);
    vec3 H = normalize(V + L);

    vec3 F0 = mix(vec3(0.04), albedo, metallic);

    float NDF = DistributionGGX(N, H, roughness);
    float G = GeometrySmith(N, V, L, roughness);
    vec3 F = FresnelSchlick(max(dot(H, V), 0.0), F0);

    vec3 nom = NDF * G * F;
    float denom = 4.0 * max(dot(N, V), 0.0) * max(dot(N, L), 0.0) + 0.0001;
    vec3 specular = nom / denom;

    vec3 kS = F;
    vec3 kD = (vec3(1.0) - kS) * (1.0 - metallic);

    float NdotL = max(dot(N, L), 0.0);

    vec3 Lo = (kD * albedo / PI + specular) * radiance * NdotL;
    return Lo;
}

vec3 CookTorrancePointLight(vec3 N, vec3 V, vec3 lightPos, vec3 worldPos, vec3 albedo, float metallic, float roughness, vec3 radiance)
{
    vec3 F0 = mix(vec3(0.04), albedo, metallic);
    vec3 L = normalize(lightPos - worldPos);
    vec3 H = normalize(V + L);

    float NDF = DistributionGGX(N, H, roughness);
    float G = GeometrySmith(N, V, L, roughness);
    vec3 F = FresnelSchlick(max(dot(H, V), 0.0), F0);

    vec3 nom = NDF * G * F;
    float denom = 4.0 * max(dot(N, V), 0.0) * max(dot(N, L), 0.0) + 0.0001;
    vec3 specular = nom / denom;

    vec3 kS = F;
    vec3 kD = (vec3(1.0) - kS) * (1.0 - metallic);

    float NdotL = max(dot(N, L), 0.0);

    vec3 Lo = (kD * albedo / PI + specular) * radiance * NdotL;
    return Lo;
}

vec3 CalculateDirectionalLight(DirectionalLight directionalLight, vec3 viewDir, vec3 normal, float shadow, vec3 albedo, float roughness, 
    float metallic)
{
    vec3 L = normalize(-directionalLight.direction);
    vec3 N = normalize(normal);

    vec3 radiance = directionalLight.color * directionalLight.intensity;

    vec3 Lo = CookTorranceDirectional(N, viewDir, L, radiance, albedo, metallic, roughness);

    return (1.0 - shadow) * Lo;
}

vec3 CalculatePointLight(PointLight pointLight, vec3 fragPos, vec3 viewDir, vec3 albedo, float roughness, vec3 normal, float metallic)
{
    vec3 N = normalize(normal);
    float dist = length(pointLight.position - fragPos);

    if (dist < 0.0001)
        return vec3(0.0);

    float attenuation = 1.0 / max(pointLight.constant + pointLight.linear * dist + pointLight.quadratic * dist * dist, 0.0001);
    vec3 radiance = pointLight.color.rgb * attenuation * pointLight.intensity;

    return CookTorrancePointLight(N, viewDir, pointLight.position, fragPos, albedo, metallic, roughness, radiance);
}

vec3 CalculateSpotLight(SpotLight spotLight, vec3 normal, vec3 fragPos, vec3 viewDir, vec3 albedo, 
    float roughness, float metallic)
{
    vec3 toLight = spotLight.position - fragPos;
    float dist = length(toLight);

    if (dist < 0.0001)
        return vec3(0.0);

    vec3 L = toLight / dist;
    vec3 N = normalize(normal);

    float theta = dot(L, normalize(-spotLight.direction));
    float innerCos = max(spotLight.cutOff, spotLight.outerCutOff);
    float outerCos = min(spotLight.cutOff, spotLight.outerCutOff);
    float epsilon = max(innerCos - outerCos, 0.0001);
    float coneFactor = clamp((theta - outerCos) / epsilon, 0.0, 1.0);

    if (coneFactor <= 0.0)
        return vec3(0.0);

    float attenuation = 1.0 / max(spotLight.constant + spotLight.linear * dist + spotLight.quadratic * dist * dist, 0.0001);

    vec3 radiance = spotLight.color.rgb * spotLight.intensity * coneFactor * attenuation;

    return CookTorranceDirectional(N, normalize(viewDir), L, radiance, albedo, metallic, clamp(roughness, 0.04, 1.0));
} 

void main()
{
    vec3 FragPos = texture(u_gPosition, TexCoords).rgb;
    if (length(FragPos) < 0.0001)
    {
        discard;
    }

    vec4 NormalMetallic = texture(u_gNormalMetallic, TexCoords);
    vec4 AlbedoRoughness = texture(u_gAlbedoRough, TexCoords);
    vec3 Normal = normalize(NormalMetallic.rgb * 2.0 - 1.0);
    //float Metallic = NormalMetallic.a;
    float Metallic = 0.0;
    vec3 Albedo = pow(AlbedoRoughness.rgb, vec3(2.2));
    float Roughness = AlbedoRoughness.a;

    vec3 viewDir = normalize(u_ViewPos - FragPos);

    float MaterialAO = texture(u_gAmbientOcclusion, TexCoords).r;
    float SSAO = u_PostProcessSettings.enableSSAO ? texture(u_SSAO, TexCoords).r : 1.0;
    //float AO = MaterialAO * SSAO;
    float AO = 0.3;

    float shadow = CalculateShadow(u_DirectionalLight.direction, Normal, FragPos);
    vec3 directLighting = CalculateDirectionalLight(u_DirectionalLight, viewDir, Normal, shadow, Albedo, Roughness, Metallic);

    for (int i = 0; i < min(u_NumberOfPointLights, MAX_POINT_LIGHTS); i++)
    {
        directLighting += CalculatePointLight(u_PointLights[i], FragPos, viewDir, Albedo, Roughness, Normal, Metallic);
    }

    for (int i = 0; i < min(u_NumberOfSpotLights, MAX_SPOT_LIGHTS); ++i)
    {
        directLighting += CalculateSpotLight(u_SpotLights[i], Normal, FragPos, viewDir, Albedo, Roughness, Metallic);
    }

    vec3 indirectDiffuse = CalculateDiffuseIBL(Normal, viewDir, Albedo, Roughness, Metallic, AO);
    vec3 indirectSpecular = vec3(0.0);
    vec3 result = directLighting + indirectDiffuse + indirectSpecular;

    result /= (result + vec3(1.0));
    result = pow(result.rgb, vec3(1.0 / max(u_PostProcessSettings.gamma, 0.0001)));
    FragColor = vec4(result, 1.0);
}