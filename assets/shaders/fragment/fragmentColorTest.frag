#version 330 core

in vec3 Normal;
in vec3 FragPos;

out vec4 FragColor;

struct ObjectModel
{
    vec3 ObjectColor;       //自身颜色
};

struct LightModel
{
    vec3 LightColor;    //光源颜色
    vec3 LightPos;      //光源位置
    float Shininess;    //高光强度
};

struct Light
{
    vec3 AmbientStrength;  //环境光强度
    vec3 DiffuseStrength;  //漫反射强度
    vec3 SpecularStrength; //镜面反射强度
};

struct Attenuation
{
    float constant;   //常数项
    float linear;     //线性项
    float quadratic;  //二次项
};

uniform ObjectModel cubesurface;
uniform LightModel light;
uniform Light lightStrength;
uniform Attenuation attenuation;

uniform vec3 viewPos;
uniform bool blinn;

void main()
{
    vec3 ambient = lightStrength.AmbientStrength * light.LightColor * cubesurface.ObjectColor;    //环境光

    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(light.LightPos - FragPos);
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = lightStrength.DiffuseStrength * diff * light.LightColor;                       //漫反射

    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 reflectDir = reflect(-lightDir, norm);
    vec3 halfwayDir = normalize(lightDir + viewDir);
    float spec = 0.0;
    if (blinn) {
        spec = pow(max(dot(halfwayDir, norm), 0.0), light.Shininess);
    }
    else {
        spec = pow(max(dot(viewDir, reflectDir), 0.0), light.Shininess);
    }
    
    vec3 specular = lightStrength.SpecularStrength * spec * light.LightColor;                     //镜面反射
    
    float distance = length(light.LightPos - FragPos);
    float attenuationFactor = 1.0 / (attenuation.constant + attenuation.linear * distance + attenuation.quadratic * (distance * distance)); //光照衰减

    vec3 result = ambient + diffuse + specular; //应用反射
    result *= attenuationFactor; // 应用衰减
    FragColor = vec4(result, 1.0);
}