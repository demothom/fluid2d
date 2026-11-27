uniform sampler2D velocity;
uniform vec3 f;
uniform vec2 pos;
uniform float dt;


void main(void)
{
    float r = 128.0;
    vec2 p = gl_TexCoord[0].st - pos;
    vec4 source = vec4(f * dt * exp(-dot(p, p) / r), 0.0);
    gl_FragData[0] = texelFetch(velocity, ivec2(gl_TexCoord[0].st), 0) + source;
}
