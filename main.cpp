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
std::vector<float> TestRectVerts = {0.2,0.2,0.0,
                    0.8,0.2,0.0,
                    0.2,0.7,0.0,
                    0.8,0.7,0.0};
std::vector<int> TestRectIndices = {0,1,2,
                        1,2,3};
std::vector<int> TestRectVertexStrides = {3};
std::vector<int> TestRectArrayPosition = {3};
std::vector<Vec2> TestRectangle = {{TestRectVerts[0],(TestRectVerts[1])},
                                    {(TestRectVerts[3]),(TestRectVerts[4])},
                                    {(TestRectVerts[9]),(TestRectVerts[10])},
                                    {(TestRectVerts[6]),(TestRectVerts[7])}};    

std::vector<Vec2> MouseCollidor = {{(TestRectVerts[0]),(TestRectVerts[1])},
                                    {(TestRectVerts[3]),(TestRectVerts[4])},
                                    {(TestRectVerts[9]),(TestRectVerts[10])},
                                    {(TestRectVerts[6]),(TestRectVerts[7])}};   
Uint32 mouseState;
SDL_Window* window;
ShaderManager* shadermanager;
VerticesIndicesObject* TestObject;
SquareButton* Button;
VerticesIndicesObject* UIsObject;
Text* PixelText;
int UICount;
bool clicked;
int WindowWidth,WindowHeight;
float mouseX, mouseY;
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

        SDL_GLContext glContext = SDL_GL_CreateContext(window);
        std::cout << gladLoadGL() << std::endl;
        // Load GL functions with GLAD
        if (!gladLoadGLLoader((GLADloadproc) SDL_GL_GetProcAddress)) {
            std::cerr << "Failed to initialize GLAD" << std::endl;
            return false;
        }
        glViewport(0,0,1600,1000);
        shadermanager = new ShaderManager();
        TestObject = new VerticesIndicesObject();
        UIsObject = new VerticesIndicesObject();
        std::cout << "Shader lOad" << std::endl;
        shadermanager->LoadShaderProgram("TestWhite.vert","TestWhite.frag","TestWhiteShader");
        shadermanager->LoadShaderProgram("Text.vert","Text.frag","TextShader"); 
        glUseProgram(shadermanager->ShaderPrograms.at(shadermanager->ShaderProgramNames["TextShader"]));
        glUniform1i(glGetUniformLocation(shadermanager->ShaderPrograms.at(shadermanager->ShaderProgramNames["TextShader"]), "text"), 0);
        TestObject->VerticesIndicesObjectInit(TestRectVerts, TestRectIndices, GL_STATIC_DRAW, TestRectVertexStrides, 1, TestRectArrayPosition, "TestWhiteVAO");
        Button = new SquareButton();
        Button->ButtonInit(1600,10,200,200,UIsObject);
        Button->shaderName = "TestWhiteShader";

        glUseProgram(shadermanager->ShaderPrograms.at(shadermanager->ShaderProgramNames["TestWhiteShader"]));
        glm::mat4 projection = glm::ortho(0.0,2000.0,0.0,2000.0);
        glUniformMatrix4fv(glGetUniformLocation(shadermanager->ShaderPrograms.at(shadermanager->ShaderProgramNames["TestWhiteShader"]), "projection"), 1, GL_FALSE, glm::value_ptr(projection));

        PixelText = new Text();
        if(PixelText->TextInit(shadermanager->ShaderPrograms.at(shadermanager->ShaderProgramNames["TextShader"])) == false){
            SDL_Log("Nupid Stiggers");
            success = false;
        }
        for(int x = 0; x < 4;x++){
            std::cout << "TestRectangle:" << TestRectangle[x].x << " Y:" << TestRectangle[x].y << std::endl;
            std::cout << "Button" << Button->Collidor[x].x << " Y:" << Button->Collidor[x].y << " " << x << std::endl;
        }
        clicked = false;
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);  
    }
    return true;
}
void render(){
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    glUseProgram(shadermanager->ShaderPrograms.at(shadermanager->ShaderProgramNames["TestWhiteShader"]));
    glBindVertexArray(TestObject->VAO.at(0));
    glDrawElementsInstanced(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0, 1);
    shadermanager->printProgramLog(shadermanager->ShaderPrograms.at(shadermanager->ShaderProgramNames["TestWhiteShader"]));

    PixelText->TextRender(shadermanager->ShaderPrograms.at(shadermanager->ShaderProgramNames["TextShader"]),"Create Rect", 1600,10,1,1,glm::vec3(0.5,0.67,0.54));
    Button->Render(shadermanager,1,UIsObject);

    PixelText->TextRender(shadermanager->ShaderPrograms.at(shadermanager->ShaderProgramNames["TextShader"]),"LMAO",500,700,5,5,glm::vec3(0.5,0.0,1.0));
    shadermanager->printShaderLog(shadermanager->ShaderProgramNames["TextShader"]);
    if(polygonsCollide(Button->Collidor,TestRectangle) == true){
        std::cout << "herro" << std::endl;
    }
    GLenum err;
    while((err = glGetError()) != GL_NO_ERROR)
    {
        std::cout << "OpenGL error: " << err << std::endl;
    }
    
}
void Cleanup(){
    //Destroy window
    SDL_DestroyWindow( window );
    window = nullptr;
    shadermanager->~ShaderManager();
    delete shadermanager;
    TestObject->~VerticesIndicesObject();
    delete TestObject;
    delete Button;
    UIsObject->~VerticesIndicesObject();
    delete UIsObject;
    Button->~SquareButton();
    delete Button;
    SDL_Quit();
}
void Update(){
    SDL_GetWindowSizeInPixels(window,&WindowWidth,&WindowHeight);
    TestRectangle = {{(TestRectVerts[0]),(TestRectVerts[1])},
                                    {(TestRectVerts[3]),(TestRectVerts[4])},
                                    {(TestRectVerts[9]),(TestRectVerts[10])},
                                    {(TestRectVerts[6]),(TestRectVerts[7])}};  
    Button->Update();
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

    if(polygonsCollide(MouseCollidor,Button->Collidor) == true){
        std::cout << "MouseCollidor: ";
        for (auto& v : MouseCollidor) std::cout << "(" << v.x << "," << v.y << ") ";
        std::cout << "\nButtonCollidor: ";
        for (auto& v : Button->Collidor) std::cout << "(" << v.x << "," << v.y << ") ";
        std::cout << std::endl;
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
                        std::cout << "Yodel iptee" << std::endl;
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
