#version 330 core

in vec2 fragTexCoord;
in vec4 fragColor;

uniform sampler2D texture0;
uniform float time;
out vec4 finalColor;
void main() {
    vec4 texColor = texture(texture0, fragTexCoord);
    vec4 color = fragColor * texColor;
    float glow = 0.5 + 0.5 * sin(time * 8.0);
    color.rgb += vec3(glow * 0.8, glow * 0.8, 0.0);
    color.a = 1.0;
    finalColor = color;
}
