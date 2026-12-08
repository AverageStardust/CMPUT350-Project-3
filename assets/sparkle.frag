#version 120

uniform sampler2D texture;
uniform float time;

void main() {
    vec4 pixel = texture2D(texture, gl_TexCoord[0].xy);

    float sparkle = max(0, sin(gl_TexCoord[0].x * 80.0 + time * 5.0) * 6.0 - 5.0);
    pixel.rgb += sparkle;

    gl_FragColor = pixel;
}
