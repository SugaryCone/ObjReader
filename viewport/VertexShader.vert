uniform mat4 modelViewMatrix;
uniform mat4 projectionMatrix;
uniform mat4 normalMatrix;
attribute vec3 vertex;

varying vec3 m_vertex;
varying vec3 a;
// out float distanceFromCamera;

void main(void)
{
    m_vertex = (modelViewMatrix * vec4(vertex, 1.0)).xyz;
    gl_Position = projectionMatrix * vec4(m_vertex, 1);

}
