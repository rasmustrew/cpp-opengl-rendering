#version 330 core
out vec4 FragColor;
  
in vec3 FragPos;
in vec3 Normal;

void main()
{
    // Normalize to [0, 1] range
    FragColor = vec4(normalize(Normal) * 0.5 + 0.5, 1.0);
}   