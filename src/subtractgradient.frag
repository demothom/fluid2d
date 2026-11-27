/* see http://http.developer.nvidia.com/GPUGems/gpugems_ch38.html */

uniform sampler2D pressure;
uniform sampler2D velocity;
uniform float halfrdx;

void main(void)
{

    ivec2 coord = ivec2(gl_TexCoord[0].st);

    vec4 pL = texelFetch(pressure, coord + ivec2(-1, 0), 0);
    vec4 pR = texelFetch(pressure, coord + ivec2( 1, 0), 0);
    vec4 pB = texelFetch(pressure, coord + ivec2( 0,-1), 0);
    vec4 pT = texelFetch(pressure, coord + ivec2( 0, 1), 0);

    vec4 vel = texelFetch(velocity, coord, 0);
    vel -= halfrdx * vec4(vec2(pR.x - pL.x, pT.x - pB.x), 0.0, 0.0);

    gl_FragData[0] = vel;
}
