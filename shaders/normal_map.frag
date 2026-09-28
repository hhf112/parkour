#version 330 core

out vec4 FragColor;

in vec2 TexCoords;
in vec3 FragPos;
in vec4 VertexColor;

struct Light{
	vec3 position;
	vec3 ambient;
	vec3 diffuse;
	vec3 specular;
};

struct Material
{
	sampler2D diffuseMap;
	sampler2D specularMap;
	sampler2D normalMap;
	sampler2D heightMap;
	vec4 meshColor;
	float diffuse;
	float shine;
};

uniform Light light;
uniform Material material;
uniform vec3 viewPos;

void main()
{// ambient
	vec3 ambient = light.ambient * VertexColor.rgb * material.meshColor.rgb * texture(material.diffuseMap, TexCoords).rgb;

	// diffuse 
	vec3 norm = normalize(texture(material.normalMap, TexCoords).rgb);
	vec3 lightDir = normalize(light.position - FragPos);
	float diff = max(dot(norm, lightDir), 0.0);
	vec3 diffuse = light.diffuse * diff * texture(material.diffuseMap, TexCoords).rgb;  

	// specular
	// vec3 viewDir = normalize(viewPos - FragPos);
	// vec3 reflectDir = reflect(-lightDir, norm);  
	// float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shine);
	// vec3 specular = light.specular * spec * texture(material.specularMap, TexCoords).rgb;  

	// vec3 result = ambient + diffuse + specular;
	vec3 result = ambient + diffuse;

	FragColor = vec4(result, 1.0);
}
