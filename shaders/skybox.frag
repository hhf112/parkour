#version 330 core
out vec4 FragColor;

in vec3 TexCoords;

struct Material {
	samplerCube cubeMap;
	float diffuse;
	float shine;
};

uniform Material material;

void main()
{    
	FragColor = texture(material.cubeMap, TexCoords);
}
