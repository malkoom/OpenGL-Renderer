#version 330 core
#define MASK_SIZE 25u

//Color de salida
layout(location = 0) out vec4 outColor;
//Variables Variantes
in vec2 texCoord;
//Textura
uniform sampler2D colorTex;
uniform sampler2D depthTex;
uniform sampler2D bloomTex;
uniform sampler2D saturationTex;

uniform float maxFactorDistance;
uniform float focalDistance;

uniform float[MASK_SIZE] convolutionMatrix; 
uniform float maskFactor; 

const vec2 texIdx[MASK_SIZE] = vec2[](
    vec2(-2.0,  2.0), vec2(-1.0,  2.0), vec2( 0.0,  2.0), vec2( 1.0,  2.0), vec2( 2.0,  2.0),
    vec2(-2.0,  1.0), vec2(-1.0,  1.0), vec2( 0.0,  1.0), vec2( 1.0,  1.0), vec2( 2.0,  1.0),
    vec2(-2.0,  0.0), vec2(-1.0,  0.0), vec2( 0.0,  0.0), vec2( 1.0,  0.0), vec2( 2.0,  0.0),
    vec2(-2.0, -1.0), vec2(-1.0, -1.0), vec2( 0.0, -1.0), vec2( 1.0, -1.0), vec2( 2.0, -1.0),
    vec2(-2.0, -2.0), vec2(-1.0, -2.0), vec2( 0.0, -2.0), vec2( 1.0, -2.0), vec2( 2.0, -2.0)
);






void main()
{
	//Sería más rápido utilizar una variable uniform el tamaño de la textura.
	vec2 ts = vec2(1.0) / vec2 (textureSize (colorTex,0));

	float depth = texture(depthTex, texCoord).r;
	

	float dof = (depth - focalDistance)
	* maxFactorDistance;
	dof = clamp (dof, 0.0, 1.0);
	dof *= dof;
	
	//vec3 color = texture(saturationTex, texCoord).rgb;
	vec3 color = vec3(0);
	
	
	for (uint i = 0u; i < MASK_SIZE; i++)
	{
	vec2 iidx = texCoord + ts * texIdx[i] * dof;
	color += texture(saturationTex, iidx,0.0).rgb * convolutionMatrix[i] * maskFactor;
	}
	


	vec3 bloom = vec3(texture(bloomTex, texCoord).rgb);
	//outColor = vec4(texture(saturationTex, texCoord).rgb, 1.0);
	color += bloom;
	outColor = vec4(color, 1.0);
	//outColor = vec4(vec3(depth), 1.0);
	//outColor = vec4(bloom, 1.0);
	
} 