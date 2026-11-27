/* see http://http.developer.nvidia.com/GPUGems/gpugems_ch38.html */

uniform float dt;
uniform sampler2D velocity;
uniform sampler2D x;
uniform float rwidth;

void main(void)
{
    vec2 coord = rwidth * (gl_TexCoord[0].st - dt * texelFetch(velocity, ivec2(gl_TexCoord[0].st), 0).xy);
    gl_FragData[0] = texture2D(x, coord);
}
