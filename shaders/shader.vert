#version 460 core
uniform mat3 uProjection;

layout(location = 0) in vec2 localPos;
layout(location = 1) in vec4 aPosRot;
layout(location = 2) in vec4 aScaleAndType;
layout(location = 3) in ivec4 aFillColor;
layout(location = 4) in ivec4 aStrokeColor;

layout(location = 0) out vec4 vFillColor;
layout(location = 1) out vec4 vStrokeColor;
layout(location = 2) out float type;

mat3 translate(float tx, float ty){
	return mat3(
		1.0, 0.0, 0.0,
		0.0, 1.0, 0.0,
		tx, ty, 1.0
	);
}

mat3 rotate(float radians){
	float c = cos(radians);
	float s = sin(radians);
	return mat3(
		c, s, 0.0,
		-s,  c, 0.0,
		0.0, 0.0, 1.0
	);
}

mat3 scale(float sx, float sy){
	return mat3(
		sx, 0.0, 0.0,
		0.0, sy, 0.0,
		0.0, 0.0, 1.0
	);
}

void main(){
	mat3 model = translate(aPosRot.x, aPosRot.y) * 
		rotate(aPosRot.z) * 
		scale(aScaleAndType.x, aScaleAndType.y);
	vec3 worldPos = model * vec3(localPos, 1.0);
	vec3 clipSpace = uProjection * worldPos;

	gl_Position = vec4(clipSpace.xy, 0.0, 1.0);

	vFillColor = vec4(aFillColor) / 255.0;
	vStrokeColor = vec4(aStrokeColor) / 255.0;
	type = aScaleAndType.z;
}