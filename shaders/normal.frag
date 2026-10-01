#version 330 core

out vec4 FragColor;

in vec2 TexCoords;
in vec3 FragPos;
in vec4 VertexColor;
in vec3 Normal;

struct Light{
	vec3 position;
	vec3 diffuse;
	vec3 ambient;
	vec3 specular;
	float linear;
	float quadratic;
	float constant;
};

struct Material
{
	sampler2D diffuseMap;
	sampler2D specularMap;
	sampler2D normalMap;
	sampler2D heightMap;
	vec4 meshColor;
	float diffuse;
	float specular;
	float ambient;
};

uniform Light light;
uniform Material material;
uniform vec3 viewPos;

void main()
{// ambient
	vec3 ambient = 0.9 * light.ambient * VertexColor.rgb * material.meshColor.rgb * texture(material.diffuseMap, TexCoords).rgb;

	// diffuse 
	vec3 norm = normalize(Normal);
	vec3 lightDir = normalize(light.position - FragPos);
	float diff = max(dot(norm, lightDir), 0.0);
	vec3 diffuse = 0.5 * light.diffuse * diff * texture(material.diffuseMap, TexCoords).rgb;  

	// specular
	vec3 viewDir = normalize(viewPos - FragPos);
	vec3 reflectDir = reflect(-lightDir, norm);  
	float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32);
	vec3 specular = 0.5 * light.specular * spec * vec3(1.0)* 0.5;

	float distance    = length(light.position - FragPos);
	float attenuation = 1.0 / (light.constant + light.linear * distance + 
					light.quadratic * (distance * distance));  

	ambient *= attenuation;
	diffuse *= attenuation;
	specular *= attenuation;

	vec3 result = ambient + diffuse + specular;
	FragColor = vec4(result, 1.0);
}
