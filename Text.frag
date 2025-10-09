#version 330 core
in vec2 TexCoords;
out vec4 FragColor;

uniform sampler2D text;
uniform vec3 textColor;

void main()
{    
    float alpha = texture(text, TexCoords).r;
    if(alpha < 0.01) discard;  // skip non-glyph pixels completely
    FragColor = vec4(textColor, 1.0);
}