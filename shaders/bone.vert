#version 430 core

layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec2 aTexCoord;
layout(location = 5) in vec4 aVertexColor; 
layout(location = 6) in ivec4 aBoneIDs; 
layout(location = 7) in vec4 aWeights;
	
	
const int MAX_BONES = 100;
const int MAX_BONE_INFLUENCE = 4;
uniform mat4 finalBonesMatrices[MAX_BONES];
	
out vec2 TexCoords;
out vec3 Normal;
out vec4 VertexColor;
out vec3 FragPos;

uniform mat4 projection;
uniform mat4 view;
uniform mat4 model;
void main()
{
	vec4 totalPosition = vec4(0.0f);
	vec3 totalNormal = vec3(0.0f);

	for(int i = 0; i < MAX_BONE_INFLUENCE; i++)
	{
		if(aBoneIDs[i] == -1) 
			continue;

		// Boundary check fallback
		if(aBoneIDs[i] >= MAX_BONES) 
		{
			totalPosition = vec4(aPos, 1.0f);
			totalNormal = aNormal;
			break;
		}

		// Accumulate weighted position
		vec4 localPosition = finalBonesMatrices[aBoneIDs[i]] * vec4(aPos, 1.0f);
		totalPosition += localPosition * aWeights[i];

		// Accumulate weighted normal
		vec3 localNormal = mat3(finalBonesMatrices[aBoneIDs[i]]) * aNormal;
		totalNormal += localNormal * aWeights[i];
	}

	mat4 viewModel = view * model;
	gl_Position = projection * viewModel * totalPosition;

	TexCoords = aTexCoord;
	Normal = mat3(model) * totalNormal; // Transforms accumulated local normal to World Space
	VertexColor = aVertexColor;
	FragPos = vec3(model * totalPosition);
}
