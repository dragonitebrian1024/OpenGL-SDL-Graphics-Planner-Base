#ifndef UI_HPP
#define UI_HPP
#include "Shaders_Objects.hpp"
#include "Position.hpp"
#include "Collision.hpp"

class SquareButton{
    public:
        std::string DisplayName;

        SquareButton();
        ~SquareButton();
        void ButtonInit(float PosX,float PosY,float width,float height,VerticesIndicesObject*UIsObject,GLuint Drawsetting,std::string vaoName,std::vector<int> NumberofElementsperVertex,int locationsCount,std::vector<int> ArrayPositionofLocations);
        float PositionX,PositionY,Width,Height;

        std::string VAOName,shaderName;

        void Render(ShaderManager* shaderManager,int Instances,VerticesIndicesObject*UIsObject);
        void Update(ShaderManager* shaderManager);

        std::vector<std::vector<Vec2>> Collidor;
        std::vector<std::vector<Vec2>> OriginCollidor;
        std::vector<float> Vertices;
        std::vector<int> Indices;
        bool Pressed;
        std::vector<bool> specificPressed;
};

class CustomButton{
    public:
        std::string DisplayName;

        CustomButton();
        ~CustomButton();
        void ButtonInit(std::vector<float> vertices,std::vector<int> indices,float width,float height,VerticesIndicesObject*UIsObject,GLuint Drawsetting,std::string vaoName,std::vector<int> NumberofElementsperVertex,int locationsCount,std::vector<int> ArrayPositionofLocations);
        float PositionX,PositionY,Width,Height;

        std::string VAOName,shaderName;

        void Render(ShaderManager* shaderManager,int Instances,VerticesIndicesObject*UIsObject);
        void Update(ShaderManager* shaderManager);

        std::vector<std::vector<Vec2>> Collidor;
        std::vector<std::vector<Vec2>> OriginCollidor;
        std::vector<float> Vertices;
        std::vector<int> Indices;
        bool Pressed;
        std::vector<bool> specificPressed;
};
#endif