#version 330

// See-through surfaces that dissolve with distance
in vec3 fragPosition;
in vec4 fragColor;

out vec4 finalColor;

uniform vec3 cameraPos;
uniform vec3 fogColor;
uniform vec4 colDiffuse;

const float fogDensity = 0.2;  // 👉 🌫️ fade strength

// 👻 See-through surfaces that fade with distance 👇
void main()
{
    float fog = clamp(1.0 - exp(-length(cameraPos - fragPosition) * fogDensity), 0.0, 1.0);
    vec3 baseColor = colDiffuse.rgb * fragColor.rgb;
    finalColor = vec4(mix(baseColor, fogColor, fog), mix(colDiffuse.a, 0.0, fog));
}
