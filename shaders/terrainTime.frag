#version 330 core
out vec4 FragColor;

in vec3 Normal;
in vec3 FragPos;
in vec2 TexCoords;


struct Material {
    sampler3D diffuse;
};

uniform vec3 viewPos;
uniform Material material;
uniform float time;





void main()
{
    // properties
    vec3 norm = normalize(Normal);
    vec3 viewDir = normalize(viewPos - FragPos);

    float z = (time + 0.5) / float(textureSize(material.diffuse, 0).z);
    vec3 result = texture(material.diffuse, vec3(TexCoords, z)).rgb;
    
    FragColor = vec4(result, 1.0);
}