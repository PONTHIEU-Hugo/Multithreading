#version 330

in  vec3 vertexPosition;      // position du sommet
in  vec4 vertexColor;      // couleur du sommet
in  mat4 transform;      // matrice d'instance

uniform mat4 mvp;  // mvp

out vec4 outCol;      // couleur vers le .fs

void main()
{
    gl_Position = mvp * (transform * vec4(vertexPosition, 1.0));
    outCol = vertexColor;
}