/* see http://http.developer.nvidia.com/GPUGems/gpugems_ch38.html */

uniform sampler2D x;
uniform sampler2D b;
uniform float alpha;
uniform float rBeta;

void main(void)
{
    ivec2 coord = ivec2(gl_TexCoord[0].st);

    vec4 xL = texelFetch(x, coord + ivec2(-1, 0), 0);
    vec4 xR = texelFetch(x, coord + ivec2( 1, 0), 0);
    vec4 xB = texelFetch(x, coord + ivec2( 0,-1), 0);
    vec4 xT = texelFetch(x, coord + ivec2( 0, 1), 0);


    vec4 bC = texelFetch(b, coord, 0);
    gl_FragColor = (xL + xR + xB + xT + alpha * bC) * rBeta;
}
