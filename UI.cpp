#include "UI.hpp"

SquareButton::SquareButton(){

}
SquareButton::~SquareButton(){
    
}

void SquareButton::ButtonInit(float PosX,float PosY,float width,float height,VerticesIndicesObject*UIsObject,GLuint Drawsetting,std::string vaoName,std::vector<int> NumberofElementsperVertex,int locationsCount,std::vector<int> ArrayPositionofLocations){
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
    UIsObject->VerticesIndicesObjectInit(Vertices,Indices,Drawsetting,NumberofElementsperVertex,locationsCount,ArrayPositionofLocations,vaoName);
    VAOName = vaoName;
    OriginCollidor.emplace_back(std::vector<Vec2>{
        { PositionX, PositionY },
        { PositionX + Width, PositionY },
        { PositionX, PositionY + height },
        { PositionX + Width, PositionY + height }
    });

    Collidor.emplace_back(OriginCollidor.back());
}


void SquareButton::Update(ShaderManager* shaderManager){
    for(int K = 0;K < Collidor.size();K++){
        for(int L = 0;L < Collidor[K].size();L++){
            Vec2 Offset;
            Offset.x = PositionX - OriginCollidor[K][0].x;
            Offset.y = PositionY - OriginCollidor[K][0].y;
            Collidor[K][L].x = OriginCollidor[K][L].x + Offset.x;
            Collidor[K][L].y = OriginCollidor[K][L].y + Offset.y;
        }
    }
}
void SquareButton::Render(ShaderManager* shaderManager,int Instances,VerticesIndicesObject*UIsObject){
    glUseProgram(shaderManager->ShaderPrograms.at(shaderManager->ShaderProgramNames[shaderName]));
    if(shaderName == "StandardRect"){
        for(int K = 0;K < Collidor.size();K++){
            glUniform1f(glGetUniformLocation(shaderManager->ShaderPrograms[shaderManager->ShaderProgramNames[shaderName]],"OffsetX"),PositionX - OriginCollidor[K][0].x);
            glUniform1f(glGetUniformLocation(shaderManager->ShaderPrograms[shaderManager->ShaderProgramNames[shaderName]],"OffsetY"),PositionY - OriginCollidor[K][0].y);
    
        }
    }
    glBindVertexArray(UIsObject->VAO.at(UIsObject->VAONames[VAOName]));
    glDrawElementsInstanced(GL_TRIANGLES, Indices.size(), GL_UNSIGNED_INT, 0, Instances);
}

CustomButton::CustomButton(){

}

CustomButton::~CustomButton(){

}

void CustomButton::ButtonInit(std::vector<float> vertices,std::vector<int> indices,float width,float height,VerticesIndicesObject*UIsObject,GLuint Drawsetting,std::string vaoName,std::vector<int> NumberofElementsperVertex,int locationsCount,std::vector<int> ArrayPositionofLocations){
    PositionX = vertices[0];
    PositionY = vertices[1];
    std::cout << "It must be----" << std::endl;
    Width = width;
    Height = height;
    Vertices = vertices;
    Indices = indices;
    UIsObject->VerticesIndicesObjectInit(Vertices,Indices,Drawsetting,NumberofElementsperVertex,locationsCount,ArrayPositionofLocations,vaoName);
    std::cout << "Maantie on kova kavella" << std::endl;
    VAOName = vaoName;
    OriginCollidor.emplace_back(std::vector<Vec2>{
        { PositionX, PositionY },
        { PositionX + Width, PositionY },
        { PositionX, PositionY + height },
        { PositionX + Width, PositionY + height }
    });

    Collidor.emplace_back(OriginCollidor.back());
}


void CustomButton::Update(ShaderManager* shaderManager){
    for(int K = 0;K < Collidor.size();K++){
        for(int L = 0;L < Collidor[K].size();L++){
            Vec2 Offset;
            Offset.x = PositionX - OriginCollidor[K][0].x;
            Offset.y = PositionY - OriginCollidor[K][0].y;
            Collidor[K][L].x = OriginCollidor[K][L].x + Offset.x;
            Collidor[K][L].y = OriginCollidor[K][L].y + Offset.y;
        }
    }
}
void CustomButton::Render(ShaderManager* shaderManager,int Instances,VerticesIndicesObject*UIsObject){
    glUseProgram(shaderManager->ShaderPrograms.at(shaderManager->ShaderProgramNames[shaderName]));
    glBindVertexArray(UIsObject->VAO.at(UIsObject->VAONames[VAOName]));
    glDrawElementsInstanced(GL_TRIANGLES, Indices.size(), GL_UNSIGNED_INT, 0, Instances);
}