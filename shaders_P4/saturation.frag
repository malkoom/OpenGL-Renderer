#version 330 core
layout(location = 0) out vec4 outColor;

in vec2 texCoord;

uniform sampler2D colorTex;
uniform float saturation;

void main()
{
	float sat = saturation;
	vec3 color = texture(colorTex, texCoord).rgb;
	float luminiscencia = color.r * 0.2 + color.g * 0.7 + color.b * 0.1;

	color = color - vec3(luminiscencia);

	outColor = vec4(vec3(color) * sat + luminiscencia, 1.0);
} 