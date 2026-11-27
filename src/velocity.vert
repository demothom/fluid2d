uniform sampler2D velocity;

void main(void)
{
    vec2 vel = texture2D(velocity, gl_MultiTexCoord0.st).rg * gl_Vertex.z;
    gl_Position = vec4(gl_Vertex.xy + vel, 0.0, 1.0);
}
