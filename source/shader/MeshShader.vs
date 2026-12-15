#version 330

in  vec3 vertexPosition;      // position du sommet
in  vec4 vertexColor;      // couleur du sommet
in  vec3 transform;      // { pos.x, pos.y, rot } du mesh entier

uniform mat4 mvp;  // mvp

out vec4 outCol;      // couleur vers le .fs

void main()
{
    float cosi = cos(transform.z);
    float sinu = sin(transform.z);
    vec2 p = vec2(vertexPosition.x * cosi - vertexPosition.y * sinu,
                  vertexPosition.x * sinu + vertexPosition.y * cosi) + transform.xy;

    gl_Position = mvp * vec4(p, vertexPosition.z, 1.0);
    outCol = vertexColor;
}