#version 330

// Moonlight + flashlight + fog
in vec3 fragPosition;
in vec3 fragNormal;
in vec2 fragTexCoord;
in vec4 fragColor;

out vec4 finalColor;

uniform vec3 cameraPos;
uniform sampler2D texture0;  // 👉 🖼️ model texture
uniform vec4 colDiffuse;        // the model's material color

// Flashlight
uniform vec3 lightPos;
uniform vec3 lightDir;
uniform float coneAngle;  // 👉 🔦 beam width
uniform float lightRange;
uniform int flashlightOn;

// Fog
uniform vec3 fogColor;
uniform float fogStart;
uniform float fogEnd;

// Moonlight
const vec3 moonDir      = normalize(vec3(-0.2, -0.6, -0.7));  // 👉 🌙 moonlight direction
const vec3 moonColor    = vec3(1.85, 1.9, 1.9);
const vec3 ambientColor = vec3(1.25);

// 🎨 Colours each pixel: moonlight + flashlight + fog 👇
void main()
{
    // Drop see-through texture pixels before doing any lighting work
    vec4 texel = texture(texture0, fragTexCoord);
    if (texel.a < 0.5) discard;  // 👉 ✂️ cut out see-through pixels

    vec3 N = normalize(fragNormal);
    float moonDiff = pow(max(dot(N, -moonDir), 0.0), 0.4);
    vec3 lighting = ambientColor + moonColor * moonDiff * 0.6;

    // Only pixels within reach pay for the flashlight
    float dist = length(cameraPos - fragPosition);
    if (flashlightOn == 1 && dist < lightRange) {
        vec3 L = normalize(lightPos - fragPosition);
        float spot = smoothstep(coneAngle, coneAngle + 0.05, dot(normalize(-lightDir), L));
        float attenuation = 1.0 - dist / lightRange;
        lighting += vec3(1.0, 0.96, 0.85) * max(dot(N, L), 0.0) * attenuation * spot;
    }

    vec3 lit = lighting * texel.rgb * colDiffuse.rgb * fragColor.rgb;
    finalColor = vec4(mix(lit, fogColor, smoothstep(fogStart, fogEnd, dist)), colDiffuse.a);
}
