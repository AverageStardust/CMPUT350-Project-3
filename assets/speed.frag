#version 120

uniform sampler2D texture;
uniform float time;

void main() {
    vec2 sampleCoord = gl_TexCoord[0].xy;
    sampleCoord.x += sin(time * 2.0 + gl_TexCoord[0].y * -1000.0) * 0.0002;

    vec4 pixel = texture2D(texture, sampleCoord);

    pixel.rgb *= 0.8;
    pixel.rgb += 0.2;

    gl_FragColor = pixel;
}
