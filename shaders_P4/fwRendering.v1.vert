#version 330 core

in vec3 inPos;	
in vec3 inColor;
in vec2 inTexCoord;
in vec3 inNormal;

uniform mat4 modelViewProj;
uniform mat4 modelView;
uniform mat4 normal;



out vec3 pos;
out vec3 norm;
out vec2 texCoord;

void main()
{
	vec4 color = vec4(inColor, 1.0);
	texCoord = inTexCoord;
	norm = (normal * vec4(inNormal, 0.0)).xyz;
	pos = (modelView * vec4(inPos, 1.0)).xyz;
	

	gl_Position =  modelViewProj * vec4 (inPos,1.0);
}
