#version 330 core

in vec2 fragTexCoord;
in vec4 fragColor;

iniform sampler2D texture0;
uniform float time;
iniform vec2 resolution;

out vec4 finalColor;

void main() {
    vec2 uv = fragTexCoord;

    vec3 colorArriba = vec3(0.05, 0.05, 0.2);
    vec3 colorAbajo = vec3(0.1, 0.3, 0.6);
    vec3 cielo = mix(colorArriba, colorAbajo, uv.y);

    float nube = sin(uv.x * 10.0 + time * 0.2) * 0.5 + sin(uv.x * 5.0 - time * 0.1) * 0.5;
    nube = max(0.0, nube + uv.y * 0.1 - 0.05);

    cielo += vec3(nube);
    finalColor = vec4(cielo, 1.0);
}