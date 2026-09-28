#version 330 core
out vec4 FragColor;

in vec3 TexCoords;

struct Material {
	samplerCube cubeMap;
};

uniform Material material;

void main()
{    
	FragColor = texture(material.cubeMap, TexCoords);
	// FragColor = vec4(3.0);
}
