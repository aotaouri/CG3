#include "Object3d.hlsli"

struct Material
{
    float32_t4 color;
    int32_t enableLighting;
    float shininess;
    float32_t4x4 uvTransform;
};

struct DirectionalLight
{
    float32_t4 color;
    float32_t3 direction;
    float intensity;
};

struct Camera
{
    float32_t3 worldPosition;
};

struct PointLight
{
    float32_t4 color; // ライトの色
    float32_t3 position; // ライトの位置
    float intensity; // 輝度
    float radius; // ライトの届く最大距離
    float decay; // 減衰率
};

struct SpotLight
{
    float32_t4 color;
    float32_t3 position;
    float32_t intensity;
    float32_t3 direction;
    float32_t distance;
    float32_t decay;
    float32_t cosAngle;
    float32_t cosFalloffStart;
};

ConstantBuffer<Material> gmaterial : register(b0);
ConstantBuffer<DirectionalLight> gDirectionalLight : register(b1);
ConstantBuffer<Camera> gCamera : register(b2);
ConstantBuffer<PointLight> gPointLight : register(b3);
ConstantBuffer<SpotLight> gSpotLight : register(b4);
Texture2D<float32_t4> gTexture : register(t0);
SamplerState gSampler : register(s0);

struct PixelShaderOutput
{
    float32_t4 color : SV_TARGET0;
};

PixelShaderOutput main(VertexShaderOutput input)
{
    PixelShaderOutput output;

    float4 transformedUV = mul(float32_t4(input.texcoord, 0.0f, 1.0f), gmaterial.uvTransform);
    float32_t4 textureColor = gTexture.Sample(gSampler, transformedUV.xy);

    if (gmaterial.enableLighting != 0)
    {
        float32_t3 normal = normalize(input.normal);
        float32_t3 toEye = normalize(gCamera.worldPosition - input.worldPosition);

        float32_t distance = length(gPointLight.position - input.worldPosition);
        float32_t factor = pow(saturate(-distance / gPointLight.radius + 1.0f), gPointLight.decay);

        // ===== DirectionalLight =====
        float NdotL = dot(normal, -gDirectionalLight.direction);
        float cosDirectional = pow(NdotL * 0.5f + 0.5f, 2.0f);
        float32_t3 diffuseDirectionalLight =
            gmaterial.color.rgb * textureColor.rgb
            * gDirectionalLight.color.rgb * cosDirectional * gDirectionalLight.intensity;

        float32_t3 halfVector = normalize(-gDirectionalLight.direction + toEye);
        float NdotH = dot(normal, halfVector);
        float specularPow = pow(saturate(NdotH), gmaterial.shininess);
        float32_t3 specularDirectionalLight =
            gDirectionalLight.color.rgb * gDirectionalLight.intensity * specularPow;

                // ===== PointLight =====
        float32_t3 pointLightDirection = normalize(input.worldPosition - gPointLight.position);

        float NdotLPoint = dot(normal, -pointLightDirection);
        float cosPoint = pow(NdotLPoint * 0.5f + 0.5f, 2.0f);
        float32_t3 diffusePointLight =
            gmaterial.color.rgb * textureColor.rgb
            * gPointLight.color.rgb * cosPoint * gPointLight.intensity * factor;

        float32_t3 halfVectorPoint = normalize(-pointLightDirection + toEye);
        float NdotHPoint = dot(normal, halfVectorPoint);
        float specularPowPoint = pow(saturate(NdotHPoint), gmaterial.shininess);
        float32_t3 specularPointLight =
            gPointLight.color.rgb * gPointLight.intensity * specularPowPoint * factor;
        
                // ===== SpotLight =====
        // 表面の1点への入射方向
        float32_t3 spotLightDirectionOnSurface = normalize(input.worldPosition - gSpotLight.position);

        // 距離による減衰（PointLightと同様）
        float32_t distanceSpot = length(gSpotLight.position - input.worldPosition);
        float32_t attenuationFactor = pow(saturate(-distanceSpot / gSpotLight.distance + 1.0f), gSpotLight.decay);

        // 角度によるFalloff（中心が1、cosAngleで0）
        float32_t cosAngleSpot = dot(spotLightDirectionOnSurface, gSpotLight.direction);
        float32_t falloffFactor = saturate((cosAngleSpot - gSpotLight.cosAngle)
                                  / (gSpotLight.cosFalloffStart - gSpotLight.cosAngle));
        
        // 色
        float32_t3 spotLightColor = gSpotLight.color.rgb * gSpotLight.intensity * attenuationFactor * falloffFactor;

        // 拡散反射
        float32_t NdotLSpot = saturate(dot(normal, -spotLightDirectionOnSurface));
        float32_t3 diffuseSpotLight = gmaterial.color.rgb * textureColor.rgb * spotLightColor * NdotLSpot;

        // 鏡面反射
        float32_t3 halfVectorSpot = normalize(-spotLightDirectionOnSurface + toEye);
        float NdotHSpot = saturate(dot(normal, halfVectorSpot));
        float specularPowSpot = pow(NdotHSpot, gmaterial.shininess);
        float32_t3 specularSpotLight = spotLightColor * specularPowSpot;

        // すべて足し合わせる
        output.color.rgb = diffuseDirectionalLight + specularDirectionalLight
                         + diffusePointLight + specularPointLight
                         + diffuseSpotLight + specularSpotLight;
        output.color.a = gmaterial.color.a * textureColor.a;
    }
    else
    {
        output.color.rgb = gmaterial.color.rgb * textureColor.rgb;
        output.color.a = gmaterial.color.a * textureColor.a;
    }

    if (textureColor.a == 0.0)
    {
        discard;
    }

    if (output.color.a == 0.0)
    {
        discard;
    }

    return output;
}