#version 460 core
uniform mat3 u_mvp;
layout(location = 0) in vec2 localPos;

void main(){
	vec3 clipSpace = u_mvp * vec3(localPos, 1.0);
	gl_Position = vec4(clipSpace.xy, 0.0, 1.0);
}