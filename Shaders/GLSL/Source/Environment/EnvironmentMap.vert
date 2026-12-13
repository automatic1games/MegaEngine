#version 460 core

layout(location = 0) in vec3 aPos;

uniform mat4 u_View;
uniform mat4 u_Projection;

out vec3 WorldPos;

void main()
{	
	WorldPos = aPos;
	mat4 rotView = mat4(mat3(u_View));
	vec4 clipPos = u_Projection * rotView * vec4(WorldPos, 1.0);
	gl_Position = vec4(clipPos.xy, 0.0, clipPos.w);
}