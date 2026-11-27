/* see http://http.developer.nvidia.com/GPUGems/gpugems_ch38.html */

uniform sampler2D tex;
uniform float scale;
uniform vec2 offset;

void main(void)
{
    gl_FragData[0] = scale * texelFetch(tex, ivec2(gl_TexCoord[0].st + offset), 0);
}
