// // FragmentShader.frag

varying vec3 m_vertex;
// out vec4 FragColor;


void main(void)
{

    vec3 color = vec3(.5, 0.94, 0.53);
    vec3 lightDir = vec3(0.0, 0.0, -2.0);
    vec3 viewDir = normalize(m_vertex);
    float diffuse = dot(viewDir, -lightDir) + length(m_vertex);
    vec3 reflectedLightDir = reflect(lightDir, viewDir);
    float specular = max(dot(reflectedLightDir, viewDir), 0.0);



    float specularAmount = 0.05;
    float diffuseAmount = 0.75;
    float ambientAmount = 1.0 - diffuseAmount;

    gl_FragColor = vec4(color, 1.0);
}








