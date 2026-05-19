#version 330 core

out float gl_FragDepth; // Variable para escribir manualmente el valor del z en el depth buffer 
layout(location = 0) out vec4 outColor;
layout(location = 1) out vec4 outBright;


in vec3 pos;
in vec3 norm;
in vec2 texCoord;

uniform sampler2D colorTex;
uniform sampler2D emiTex;

float farPlane = 50.0;
float nearPlane = 1.0;

//Propiedades del objeto
vec3 Ka;
vec3 Kd;
vec3 Ks;
vec3 N;
float alpha = 500.0;
vec3 Ke;

//Propiedades de la luz
vec3 Ia = vec3 (0.3);
vec3 Id = vec3 (1.0);
vec3 Is = vec3 (0.7);
vec3 lpos = vec3 (0.0); 

vec3 shade();
float LinearizeDepth(float depth); 

void main()
{
	Ka = texture(colorTex, texCoord).rgb;
	Kd = texture(colorTex, texCoord).rgb;
	Ke = texture(emiTex, texCoord).rgb;
	Ks = vec3 (1.0);

	N = normalize (norm);
	
	

	vec4 color = vec4(shade(), 1.0);
	
	gl_FragDepth = LinearizeDepth(gl_FragCoord.z) / farPlane;  //Pasar al depth buffer la profundidad
	
	vec3 targetColor = vec3(0.35, 0.85, 0.75); 
	float dist = distance(color.rgb, targetColor);

	vec4 brightColor = dist < 0.5 ? color : vec4(0, 0, 0, 1);

	outColor = color;
	outBright = brightColor;
}

vec3 shade()
{
	vec3 c = vec3(0.0);
	c = Ia * Ka;

	vec3 L = normalize (lpos - pos);
	vec3 diffuse = Id * Kd * dot (L,N);
	c += clamp(diffuse, 0.0, 1.0);
	
	vec3 V = normalize (-pos);
	vec3 R = normalize (reflect (-L,N));
	float factor = max (dot (R,V), 0.01);
	vec3 specular = Is*Ks*pow(factor,alpha);
	c += clamp(specular, 0.0, 1.0);

	c+=Ke;
	
	return c;
}

float LinearizeDepth(float depth) 
{
    float z = depth * 2.0 - 1.0; 
    return (2.0 * nearPlane * farPlane) / (farPlane + nearPlane - z * (farPlane - nearPlane));

}
