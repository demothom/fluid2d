uniform sampler2D densityTexture;
uniform float rwidth;

void main(void)
{
    gl_FragColor = vec4(texture(densityTexture, rwidth * gl_TexCoord[0].st).xyz, 1.0);
}
