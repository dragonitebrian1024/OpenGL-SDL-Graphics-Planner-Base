#include <glad/glad.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_ttf.h>
#include <iostream>
#include <string>
#include "Shaders_Objects.hpp"
#include "UI.hpp"
#include <random>
#include "Text.hpp"
TTF_Font* gFont{ nullptr };
std::vector<float> SettingRectVerts = {1500,250,0.0,    0.4,0.9,0.1,1.0,
                    2000,250,0.0,    0.4,0.9,0.1,1.0,
                    1500,2000,0.0,   0.4,0.9,0.1,1.0,
                    2000,2000,0.0,    0.4,0.9,0.1,1.0};

std::vector<float> InstancedButtonRectVerts = {800,700,0.0,    0.2,0.9,0.1,1.0,
                    1200,700,0.0,    0.2,0.4,0.1,1.0,
                    800,1300,0.0,   0.2,0.9,0.1,1.0,
                    1200,1300,0.0,    0.2,0.9,0.1,1.0};     
                    
std::vector<float> OffsetsInstancedButton = {200,100,0.0,
                                            400,200,0.0};
std::vector<int> SettingRectIndices = {0,1,2,
                        1,2,3};
std::vector<int> SettingRectVertexStrides = {3,4};
std::vector<int> SettingRectArrayPosition = {3,4};
std::vector<Vec2> SettingRectangle = {{SettingRectVerts[0],(SettingRectVerts[1])},
                                    {(SettingRectVerts[3]),(SettingRectVerts[4])},
                                    {(SettingRectVerts[9]),(SettingRectVerts[10])},
                                    {(SettingRectVerts[6]),(SettingRectVerts[7])}};    

std::vector<Vec2> MouseCollidor = {{(SettingRectVerts[0]),(SettingRectVerts[1])},
                                    {(SettingRectVerts[3]),(SettingRectVerts[4])},
                                    {(SettingRectVerts[9]),(SettingRectVerts[10])},
                                    {(SettingRectVerts[6]),(SettingRectVerts[7])}};   
Uint32 mouseState;
SDL_Window* window;
ShaderManager* shadermanager;
VerticesIndicesObject* TestObject;

SquareButton* Button;
SquareButton* TextFields;
CustomButton* InstancedButton;
VerticesIndicesObject* UIsObject;
VerticesIndicesObject* TestInstancingObject;
float SelectedXPos,SelectedYPos,SelectedWidth,SelectedHeight;

std::vector<SquareButton*> CreatedRects;
Text* PixelText;

int UICount;
bool clicked,held;
int WindowWidth,WindowHeight;
float mouseX, mouseY;
int ChosenCohort,ChosenIndex;
float OldWindowWidth,OldWindowHeight;
int ShownIndex;
bool init(){
    std::cout << "start" << std::endl;
    bool success {true};
    std::string fontPath{ "small_pixel.ttf" };
    if( SDL_Init( SDL_INIT_VIDEO ) == false )
    {
        SDL_Log( "SDL could not initialize! SDL error: %s\n", SDL_GetError() );
        success = false;
    }
    else
    {
        std::cout << "Before Attributes" << std::endl;
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
        std::cout << "GL_SetAttribute" << std::endl;
        window = SDL_CreateWindow("OpenGL + GLAD",1600, 1000,
            SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);
        SDL_DisplayID display = SDL_GetDisplayForWindow(window);
        SDL_Rect displayBounds;
        SDL_GetDisplayBounds(display, &displayBounds);

        int screenWidth  = displayBounds.w;
        int screenHeight = displayBounds.h;
        SDL_MaximizeWindow(window);
        SDL_GLContext glContext = SDL_GL_CreateContext(window);
        std::cout << gladLoadGL() << std::endl;
        // Load GL functions with GLAD
        if (!gladLoadGLLoader((GLADloadproc) SDL_GL_GetProcAddress)) {
            std::cerr << "Failed to initialize GLAD" << std::endl;
            return false;
        }
        SDL_GetWindowSizeInPixels(window,&WindowWidth,&WindowHeight);
        glViewport(0,0,WindowWidth,WindowHeight);
        shadermanager = new ShaderManager();
        TestObject = new VerticesIndicesObject();
        UIsObject = new VerticesIndicesObject();
        std::cout << "Shader lOad" << std::endl;
        shadermanager->LoadShaderProgram("UIElements.vert","UIElements.frag","UIElements");
        shadermanager->LoadShaderProgram("TestWhite.vert","TestWhite.frag","TestWhiteShader");
        shadermanager->LoadShaderProgram("Text.vert","Text.frag","TextShader"); 
        shadermanager->LoadShaderProgram("StandardRect.vert","TestWhite.frag","StandardRect");
        shadermanager->LoadShaderProgram("InstancingUniform.vert","InstancingUniform.frag","InstancedUIUniform");
        std::cout << "NEGRIDER " << glGetError() << std::endl;
        glUseProgram(shadermanager->ShaderPrograms.at(shadermanager->ShaderProgramNames["TextShader"]));
        glUniform1i(glGetUniformLocation(shadermanager->ShaderPrograms.at(shadermanager->ShaderProgramNames["TextShader"]), "text"), 0);
        glUseProgram(shadermanager->ShaderPrograms.at(shadermanager->ShaderProgramNames["UIElements"]));
        TestObject->VerticesIndicesObjectInit(SettingRectVerts, SettingRectIndices, GL_STATIC_DRAW, SettingRectVertexStrides, 2, SettingRectArrayPosition, "SettingBoardVAO");
        //Button for creating rectangles
        Button = new SquareButton();
        Button->ButtonInit(1600,10,200,200,UIsObject,GL_STATIC_DRAW,"Button",{3},1,{3});
        Button->shaderName = "TestWhiteShader";
        std::cout << "Ara washi" << std::endl;
        InstancedButton = new CustomButton();
        InstancedButton->ButtonInit(InstancedButtonRectVerts,{0,1,2,1,2,3},400,600,UIsObject,GL_STATIC_DRAW,"InstancingTest",{3,4},2,{3,4});
        InstancedButton->shaderName = "InstancedUIUniform";
        std::cout << "Wenn die leute fragen" << std::endl;
        glUseProgram(shadermanager->ShaderPrograms.at(shadermanager->ShaderProgramNames["TestWhiteShader"]));
        glm::mat4 projection = glm::ortho(0.0,2000.0,0.0,2000.0);
        glUniformMatrix4fv(glGetUniformLocation(shadermanager->ShaderPrograms.at(shadermanager->ShaderProgramNames["TestWhiteShader"]), "projection"), 1, GL_FALSE, glm::value_ptr(projection));

        glUseProgram(shadermanager->ShaderPrograms.at(shadermanager->ShaderProgramNames["StandardRect"]));
        glUniformMatrix4fv(glGetUniformLocation(shadermanager->ShaderPrograms.at(shadermanager->ShaderProgramNames["StandardRect"]), "projection"), 1, GL_FALSE, glm::value_ptr(projection));
        
        glUseProgram(shadermanager->ShaderPrograms.at(shadermanager->ShaderProgramNames["UIElements"]));
        glUniformMatrix4fv(glGetUniformLocation(shadermanager->ShaderPrograms.at(shadermanager->ShaderProgramNames["UIElements"]), "projection"), 1, GL_FALSE, glm::value_ptr(projection));
        
        glUseProgram(shadermanager->ShaderPrograms.at(shadermanager->ShaderProgramNames["InstancedUIUniform"]));
        glUniformMatrix4fv(glGetUniformLocation(shadermanager->ShaderPrograms.at(shadermanager->ShaderProgramNames["InstancedUIUniform"]), "projection"), 1, GL_FALSE, glm::value_ptr(projection));
        
        
        PixelText = new Text();
        if(PixelText->TextInit(shadermanager->ShaderPrograms.at(shadermanager->ShaderProgramNames["TextShader"])) == false){
            SDL_Log("Nupid Stiggers");
            success = false;
        }
        std::cout << "Glyph Information:bitmap_left,width,bitmap_top,height" << std::endl;
        std::cout << PixelText->face->glyph->bitmap_left << std::endl;
        std::cout << PixelText->face->glyph->bitmap.width << std::endl;
        std::cout << PixelText->face->glyph->bitmap_top << std::endl;
        std::cout << PixelText->face->glyph->bitmap.rows << std::endl;
        for(int x = 0; x < 4;x++){
            std::cout << "SettingRectangle:" << SettingRectangle[x].x << " Y:" << SettingRectangle[x].y << std::endl;
            std::cout << "Button" << Button->Collidor[0][x].x << " Y:" << Button->Collidor[0][x].y << " " << x << std::endl;
        }
        clicked = false;
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        SelectedXPos = 0;
        SelectedYPos = 0;
        SelectedWidth = 100;
        SelectedHeight = 100;
        Button->Pressed = false;

        OldWindowWidth = 1600;
        OldWindowHeight = 1000;
        ChosenCohort = 0;
        ChosenIndex = -1;
        ShownIndex = -1;
    }
    return true;
}
void render(){
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    PixelText->TextRender(shadermanager->ShaderPrograms.at(shadermanager->ShaderProgramNames["TextShader"]),"X:",1610,300,30,50,glm::vec3(0.0,0.0,0.0));
    PixelText->TextRender(shadermanager->ShaderPrograms.at(shadermanager->ShaderProgramNames["TextShader"]),"Y:",1610,440,30,50,glm::vec3(0.0,0.0,0.0));
    if(ShownIndex > -1){
        PixelText->TextRender(shadermanager->ShaderPrograms.at(shadermanager->ShaderProgramNames["TextShader"]),std::to_string(CreatedRects[ShownIndex]->PositionX),1700,300,200,120,glm::vec3(0.0,0.0,0.0));
        PixelText->TextRender(shadermanager->ShaderPrograms.at(shadermanager->ShaderProgramNames["TextShader"]),std::to_string(CreatedRects[ShownIndex]->PositionY),1700,440,200,120,glm::vec3(0.0,0.0,0.0));
    }

    glUseProgram(shadermanager->ShaderPrograms.at(shadermanager->ShaderProgramNames["InstancedUIUniform"]));
    for (unsigned int i = 0; i < 2; i++) {
        std::string G = "Offsets[" + std::to_string(i) + "]";
        glUniform3f(glGetUniformLocation(shadermanager->ShaderPrograms.at(shadermanager->ShaderProgramNames["InstancedUIUniform"]),G.c_str()), OffsetsInstancedButton[i * 3], OffsetsInstancedButton[i * 3 + 1],OffsetsInstancedButton[i * 3 + 2]);
    }
    InstancedButton->Render(shadermanager,2,UIsObject);

    glUseProgram(shadermanager->ShaderPrograms.at(shadermanager->ShaderProgramNames["UIElements"]));
    glBindVertexArray(TestObject->VAO.at(TestObject->VAONames["SettingBoardVao"]));
    glDrawElementsInstanced(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0, 1);
    shadermanager->printProgramLog(shadermanager->ShaderPrograms.at(shadermanager->ShaderProgramNames["UIElements"]));

    PixelText->TextRenderMultiline(shadermanager->ShaderPrograms.at(shadermanager->ShaderProgramNames["TextShader"]),"Create Rect", 1615,120,180,100,300,50,36,glm::vec3(0.5,0.67,0.54));
    Button->Render(shadermanager,1,UIsObject);

    PixelText->TextRender(shadermanager->ShaderPrograms.at(shadermanager->ShaderProgramNames["TextShader"]),"LMAO",500,700,100,100,glm::vec3(0.5,0.0,1.0));
    PixelText->TextRenderMultiline(shadermanager->ShaderPrograms.at(shadermanager->ShaderProgramNames["TextShader"]),"Remplis ton coeur dans vain rebelle", 10,1000,400,300,800,500,36,glm::vec3(0.1,0.2,0.3));
    
    shadermanager->printShaderLog(shadermanager->ShaderProgramNames["TextShader"]);
    for(int x = 0;x < CreatedRects.size();x++){
        CreatedRects[x]->Render(shadermanager,1,UIsObject);
    }
    if(polygonsCollide(Button->Collidor[0],SettingRectangle) == true){
        std::cout << "herro" << std::endl;
    }
    GLenum err;
    while((err = glGetError()) != GL_NO_ERROR)
    {
        std::cout << "OpenGL error: " << err << std::endl;
    }
    ChosenCohort = 0;
    ChosenIndex = -1;
}
void Cleanup(){
    //Destroy window
    SDL_DestroyWindow( window );
    window = nullptr;
    delete shadermanager;
    delete TestObject;
    delete Button;
    delete UIsObject;
    for(int x = 0;x < CreatedRects.size();x++){
        delete CreatedRects[x];
        CreatedRects[x] = nullptr;
    }
    delete InstancedButton;
    
    InstancedButton = nullptr;
    TestObject = nullptr;
    Button = nullptr;
    UIsObject = nullptr;

    SDL_Quit();
}

void Update(){
    SDL_GetWindowSizeInPixels(window,&WindowWidth,&WindowHeight);
    SettingRectangle = {{(SettingRectVerts[0]),(SettingRectVerts[1])},
                                    {(SettingRectVerts[3]),(SettingRectVerts[4])},
                                    {(SettingRectVerts[9]),(SettingRectVerts[10])},
                                    {(SettingRectVerts[6]),(SettingRectVerts[7])}};  
    Button->Update(shadermanager);
    float fx = static_cast<float>(mouseX);
    float fy = static_cast<float>(mouseY);
    float fWindowWidth = static_cast<float>(WindowWidth);
    float fWindowHeight = static_cast<float>(WindowHeight);

    float mouseX2000 = (fx / fWindowWidth) * 2000.0f;
    float mouseY2000 = 2000 - (fy / fWindowHeight) * 2000.0f;

    MouseCollidor = {
        {mouseX2000 - 5, mouseY2000 - 5},
        {mouseX2000 + 5, mouseY2000 - 5},
        {mouseX2000 + 5, mouseY2000 + 5},
        {mouseX2000 - 5, mouseY2000 + 5}
    };

    //clicked create rect
    if(clicked == true && Button->Pressed == false){
        ShownIndex = -1;
        if(polygonsCollide(MouseCollidor,Button->Collidor[0]) == true){
            std::cout << "MouseCollidor: ";
            for (auto& v : MouseCollidor) std::cout << "(" << v.x << "," << v.y << ") ";
            std::cout << "\nButtonCollidor: ";
            for (auto& v : Button->Collidor[0]) std::cout << "(" << v.x << "," << v.y << ") ";
            std::cout << std::endl;
            SquareButton* DerButton = new SquareButton();
            DerButton->ButtonInit(SelectedXPos,SelectedYPos,SelectedWidth,SelectedHeight,UIsObject,GL_DYNAMIC_DRAW,"CreatedRect" + std::to_string(CreatedRects.size()),{3},1,{3});//Edit this for more customized buttons. Also test out the uniform instancing tomorrow
            std::cout << "ZAIBATSU!! " << glGetError() << std::endl;
            DerButton->shaderName = "StandardRect";
            DerButton->Update(shadermanager);
            std::cout << "ZAIBATSU!! " << glGetError() << std::endl;
            CreatedRects.push_back(DerButton);
            std::cout << "Angang " << DerButton->PositionX - 5 << " " << DerButton->PositionY + 5 << std::endl; 
        }
        //layer system,selection system,tool system all need to be established
        //Cohort system means was it rects,polygon,ui etc selected
        Button->Pressed = true;
    }
    else if(clicked == false){
        Button->Pressed = false;
    }
    if(held == true){
        ChosenIndex = -1;
        for(int c = 0;c < CreatedRects.size();c++){
            if(polygonsCollide(MouseCollidor,CreatedRects[CreatedRects.size() - 1 - c]->Collidor[0]) == true){
                ChosenCohort = 1;
                ChosenIndex = CreatedRects.size() - 1 - c;
                ShownIndex = ChosenIndex;
                std::cout << "QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ" << std::endl;
            }
        }
    }
    for(int x = 0;x < CreatedRects.size();x++){
        CreatedRects[x]->Update(shadermanager);
    }
    if(ChosenIndex > -1){
        switch(ChosenCohort){
            case 0:
                break;
            case 1:
                CreatedRects[ChosenIndex]->PositionX = mouseX2000 - CreatedRects[ChosenIndex]->Width / 2;
                CreatedRects[ChosenIndex]->PositionY = mouseY2000 - CreatedRects[ChosenIndex]->Height / 2;
                std::cout << "OOT" << std::endl;
                std::cout << CreatedRects[ChosenIndex]->Collidor[0][0].x << " " << CreatedRects[ChosenIndex]->Collidor[0][0].y << std::endl;
                std::cout << "Nigman" << std::endl;
                std::cout << CreatedRects[ChosenIndex]->PositionX << " " << CreatedRects[ChosenIndex]->PositionY << std::endl;
                
                break;
        }
    }
}
int main(){
    //Final exit code
    int exitCode{ 0 };

    //Initialize
    if( init() == false )
    {
        SDL_Log( "Unable to initialize program!\n" );
        exitCode = 1;
    }//FUlly implement text fields and add number text. 
    else
    {
            //The quit flag
            bool quit{ false };
            glEnable(GL_DEPTH_TEST);
            glDisable(GL_CULL_FACE);
             //The main loop
            held = false;
            while( quit == false )
            {
                //The event data
                SDL_Event e;
                SDL_zero( e );
                while (SDL_PollEvent(&e)) {
                    clicked = false;
                    if (e.type == SDL_EVENT_QUIT) {
                        quit = true;
                    }
                    else if(e.type == SDL_EVENT_MOUSE_BUTTON_DOWN){
                        clicked = true;
                        held = true;
                        std::cout << "Yodel iptee" << std::endl;
                    }
                    else if(e.type == SDL_EVENT_MOUSE_BUTTON_UP){
                        held = false;
                        std::cout << "Unc" << std::endl;
                    }
                }
                mouseState = SDL_GetMouseState(&mouseX, &mouseY);
                Update();
                glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
                render();
                SDL_GL_SwapWindow(window);
            }
            Cleanup();
    }
    return 0;
}
