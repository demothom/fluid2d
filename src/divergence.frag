/* see http://http.developer.nvidia.com/GPUGems/gpugems_ch38.html */

uniform sampler2D velocity;
uniform sampler2D obstacle;
uniform float halfrdx;

void main(void)
{

    ivec2 coord = ivec2(gl_TexCoord[0].st);
//    vec4 wL = textureOffset(velocity, gl_TexCoord[0].st, ivec2(-1, 0));
//    vec4 wR = textureOffset(velocity, gl_TexCoord[0].st, ivec2( 1, 0));
//    vec4 wB = textureOffset(velocity, gl_TexCoord[0].st, ivec2( 0,-1));
//    vec4 wT = textureOffset(velocity, gl_TexCoord[0].st, ivec2( 0, 1));

    vec4 wL = texelFetch(velocity, coord + ivec2(-1, 0), 0);
    vec4 wR = texelFetch(velocity, coord + ivec2( 1, 0), 0);
    vec4 wB = texelFetch(velocity, coord + ivec2( 0,-1), 0);
    vec4 wT = texelFetch(velocity, coord + ivec2( 0, 1), 0);

    gl_FragData[0] = vec4(halfrdx * (wR.x - wL.x + wT.y - wB.y));
}
