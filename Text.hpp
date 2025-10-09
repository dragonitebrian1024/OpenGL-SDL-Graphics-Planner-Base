#include "Shaders_Objects.hpp"
#include "stb_image.h"
#include <ft2build.h>
#include FT_FREETYPE_H
#include "Position.hpp"  
#ifndef TEXT_HPP
#define TEXT_HPP
class Text{
    public:
        Text();
        ~Text();
        bool TextInit(GLuint Shader);
        struct Character {
            unsigned int TextureID;  // ID handle of the glyph texture
            glm::ivec2   Size;       // Size of glyph
            glm::ivec2   Bearing;    // Offset from baseline to left/top of glyph
            unsigned int Advance;    // Offset to advance to next glyph
        };
        std::map<char, Character> Characters;
        GLuint VAO;
        GLuint VBO;
        FT_Face face;
        void TextRenderMultiline(GLuint &Shader, std::string text, float x, float y,float BoxW,float BoxH, float Textwidth,float Textheight,float RowMargin, glm::vec3 color);
        //User must provide the Shader themselves
        void TextRender(GLuint &Shader, std::string text, float x, float y, float Textwidth,float Textheight, glm::vec3 color);
};
#endif


