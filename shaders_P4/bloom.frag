#version 330 core
#define MASK_SIZE 9u

//Color de salida
layout(location = 0) out vec4 outBloom;
//Variables Variantes
in vec2 texCoord;
//Textura

uniform sampler2D brightTex;

float weight[5] = float[](0.227027, 0.1945946, 0.1216216, 0.054054, 0.016216);

void main()
{
	vec2 tex_offset = 1.0 / textureSize(brightTex, 0);
    vec3 result = texture(brightTex, texCoord + vec2(tex_offset.x * 0, 0.0)).rgb * weight[0];

    for ( int i = 1; i < 5; ++i)
        {
            result += texture(brightTex, texCoord + vec2(tex_offset.x * i, 0.0)).rgb * weight[i];
            result += texture(brightTex, texCoord - vec2(tex_offset.x * i, 0.0)).rgb * weight[i];
        }





	outBloom = vec4(result, 1.0);
	//outBloom = vec4(1.0, 0.0, 0.0, 1.0);   //Rojo xra debuggear



}