#include "UI.hpp"

SquareButton::SquareButton(){

}
SquareButton::~SquareButton(){
    
}

void SquareButton::ButtonInit(float PosX,float PosY,float width,float height,VerticesIndicesObject*UIsObject){
    PositionX = PosX;
    PositionY = PosY;
    Width = width;
    Height = height;
    Vertices = {(PosX),(PosY),0.0,
                (PosX + width),(PosY),0.0,
                (PosX),(PosY + height),0.0,
                (PosX + width),(PosY + height),0.0};
    Indices = {0,1,2,
            1,2,3};
    UIsObject->VerticesIndicesObjectInit(Vertices,Indices,GL_STATIC_DRAW,{3},1,{3},"Button");
    VAOName = "Button";
    Collidor = {{(Vertices[0]),(Vertices[1])}
    ,{(Vertices[3]),(Vertices[4])},
    {(Vertices[9]),(Vertices[10])},
    {(Vertices[6]),(Vertices[7])}};
}
void SquareButton::Update(){
    Collidor = {{(Vertices[0]),(Vertices[1])}
    ,{(Vertices[3]),(Vertices[4])},
    {(Vertices[9]),(Vertices[10])},
    {(Vertices[6]),(Vertices[7])}};
}
void SquareButton::Render(ShaderManager* shaderManager,int Instances,VerticesIndicesObject*UIsObject){
    glUseProgram(shaderManager->ShaderPrograms.at(shaderManager->ShaderProgramNames[shaderName]));
    glBindVertexArray(UIsObject->VAO.at(UIsObject->VAONames[VAOName]));
    glDrawElementsInstanced(GL_TRIANGLES, Indices.size(), GL_UNSIGNED_INT, 0, Instances);
}