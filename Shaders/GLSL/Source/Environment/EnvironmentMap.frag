#version 460 core

out vec4 FragColor;
in vec3 WorldPos;

uniform samplerCube u_EnvironmentMap;

void main()
{
	vec3 mapColor = texture(u_EnvironmentMap, WorldPos).rgb;
	mapColor /= (mapColor + vec3(1.0));
	mapColor = pow(mapColor, vec3(1.0/2.2));
	FragColor = vec4(mapColor, 1.0);
}