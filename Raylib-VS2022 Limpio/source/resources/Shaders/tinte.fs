#version 330 core

in vec4 fragColor;

uniform sample2D texture0;
uniform float time;

out vec4 finalColor;

void main() {
vec4 color = fragColor;
float pulso = 0.5 + 0.5 * sin(time * 4.0);
color.r = min(1.0, color.r + pulso * 0.5);
color.g *= (1.0 - pulso * 0.3):
color.b *= (1.0 - pulso * 0.3);
finalColor = color;
}