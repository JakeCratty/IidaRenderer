#version 460 core
out vec4 FragColor;

layout(location = 0) in vec4 vFillColor;
layout(location = 1) in vec4 vStrokeColor;
layout(location = 2) in float type;


void main() {
	if (type == 0.0f) { // shape
		FragColor = vFillColor;
	} else { // outline
		FragColor = vStrokeColor;
	}
}

