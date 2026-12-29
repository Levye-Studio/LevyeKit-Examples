#version 330

in vec2 fragTexCoord;
in vec4 fragColor;

uniform sampler2D texture0;
uniform vec4 colDiffuse;
uniform float time;

out vec4 finalColor;

void main() {
    vec4 tex = texture(texture0, fragTexCoord);

    float pulse = 0.5 + 0.5 * sin(time * 3.0);

    vec3 tint = mix(
        vec3(1.0),
	vec3(0.2, 1.0, 0.3),
        pulse
    );

    finalColor = tex * colDiffuse * fragColor;
    finalColor.rgb *= tint;
}