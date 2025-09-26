#ifndef UI_HPP
#define UI_HPP
#include "Shaders_Objects.hpp"
#include "Position.hpp"
#include "Collision.hpp"

class SquareButton{
    public:
        SquareButton();
        ~SquareButton();
        void ButtonInit(float PosX,float PosY,float width,float height,VerticesIndicesObject*UIsObject);
        float PositionX,PositionY,Width,Height;
        std::string VAOName,shaderName;
        void Render(ShaderManager* shaderManager,int Instances,VerticesIndicesObject*UIsObject);
        void Update();
        std::vector<Vec2> Collidor;
    private:
        std::vector<float> Vertices;
        std::vector<int> Indices;
};
#endif