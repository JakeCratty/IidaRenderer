#version 460 core
out vec4 FragColor;
uniform int type;
uniform vec4 fillColor;
uniform vec4 strokeColor;


void main() {
	if (type == 0) { // shape
		FragColor = fillColor;
	} else { // outline
		FragColor = strokeColor;
	}
}