#version 330 core

out vec4 FragColor;

in vec2 TexCoords;
in vec3 FragPos;
in vec4 VertexColor;
in vec3 Normal;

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

uniform Material material;

void main()
{// ambient
	FragColor = VertexColor * material.meshColor;

}
