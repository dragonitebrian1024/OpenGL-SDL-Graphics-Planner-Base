#ifndef SHADERS_OBJECTS_HPP
#define SHADERS_OBJECTS_HPP

#include <glad/glad.h>
#include <SDL3/SDL.h>
#include <iostream>
#include <SDL3/SDL_opengl.h>
#include <vector>
#include <string>
#include <map>
#include <fstream>
#include "glm/glm.hpp"
#include "glm/matrix.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtc/type_ptr.hpp"

std::string get_file_contents(const char* filename);

class ShaderManager{
    public:
        ShaderManager();
        ~ShaderManager();

        std::vector<GLuint> ShaderPrograms;
        std::map<std::string,int> ShaderProgramNames;
        void LoadShaderProgram(const char* Vertexfilename,const char* Fragfilename,std::string ShaderName);
        void printProgramLog(GLuint program);
        void printShaderLog(GLuint shader);
};

class VerticesIndicesObject{
    public:
        std::vector<GLuint> VBO;
        std::vector<GLuint> EBO;
        std::vector<GLuint> VAO;
        std::map<std::string,int> VAONames;
        void VerticesIndicesObjectInit(std::vector<float> vertices,std::vector<int> indices,GLuint DrawingSetting,std::vector<int> NumberofElementsperVertex,int locationsCount,std::vector<int> ArrayPositionofLocations,std::string VAOName);
        void VerticesIndicesObjectInitMultiVAO(int Instances,std::vector<std::vector<float>> vertices,std::vector<std::vector<int>> indices,std::vector<GLuint> DrawingSetting,std::vector<std::vector<int>> NumberofElementsperVertex,std::vector<int> locationsCount,std::vector<std::vector<int>> ArrayPositionofLocations,std::vector<std::string> VAOName);
        void VerticesIndicesObjectInitInstancing(std::vector<float> vertices,std::vector<int> indices,std::vector<float> offsets,GLuint DrawingSetting,std::vector<int> NumberofElementsperVertex,int locationsCount,std::vector<int> ArrayPositionofLocations,std::string VAOName);
        VerticesIndicesObject();
        ~VerticesIndicesObject();
};

#endif // SHADERS_OBJECTS_HPP