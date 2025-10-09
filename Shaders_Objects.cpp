#include "Shaders_Objects.hpp"

ShaderManager::ShaderManager(){

}
ShaderManager::~ShaderManager(){
    for(int x = 0;x < ShaderPrograms.size();x++){
        glDeleteProgram(ShaderPrograms[x]);
    }
}

std::string get_file_contents(const char* filename)
{
	std::ifstream in(filename, std::ios::binary);
	if (in)
	{
		std::string contents;
		in.seekg(0, std::ios::end);
		contents.resize(in.tellg());
		in.seekg(0, std::ios::beg);
		in.read(&contents[0], contents.size());
		in.close();
		return(contents);
	}
	throw(errno);
}

void ShaderManager::LoadShaderProgram(const char* Vertexfilename,const char* Fragfilename,std::string ShaderName){
     // --- Build Shaders ---
    GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
    std::string VertexShaderCode = get_file_contents(Vertexfilename);
    std::string FragmentShaderCode = get_file_contents(Fragfilename);
    const char* vertexSource = VertexShaderCode.c_str();
	const char* fragmentSource = FragmentShaderCode.c_str();

    glShaderSource(vertexShader, 1, &vertexSource, NULL);
    glCompileShader(vertexShader);

    // After glCompileShader(vertexShader)
    GLint success;
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        std::cout << "Vertex shader compilation failed!\n";
        printShaderLog(vertexShader);
    }

    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentSource, NULL);
    glCompileShader(fragmentShader);
    // After glCompileShader(fragmentShader)
    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        std::cout << "Fragment shader compilation failed!\n";
        printShaderLog(fragmentShader);
    }

    // Shader Program
    GLuint shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
    std::cout << "ShaderPrograms.size() before push: " << ShaderPrograms.size() << std::endl;
    ShaderPrograms.push_back(shaderProgram);
    std::cout << "ShaderPrograms.size() after push: " << ShaderPrograms.size() << std::endl;
    ShaderProgramNames[ShaderName] = ShaderPrograms.size() - 1;
    std::cout << "ShaderProgramNames[" << ShaderName << "] = " << ShaderProgramNames[ShaderName] << std::endl;
}

void ShaderManager::printProgramLog( GLuint program )
{
    //Make sure name is shader
    if( glIsProgram( program ) )
    {
        //Program log length
        int infoLogLength = 0;
        int maxLength = infoLogLength;
        
        //Get info string length
        glGetProgramiv( program, GL_INFO_LOG_LENGTH, &maxLength );
        
        //Allocate string
        char* infoLog = new char[ maxLength ];
        
        //Get info log
        glGetProgramInfoLog( program, maxLength, &infoLogLength, infoLog );
        if( infoLogLength > 0 )
        {
            //Print Log
            printf( "%s\n", infoLog );
        }
        
        //Deallocate string
        delete[] infoLog;
    }
    else
    {
        printf( "Name %d is not a program\n", program );
    }
}

void ShaderManager::printShaderLog( GLuint shader )
{
    //Make sure name is shader
    if( glIsShader( shader ) )
    {
        //Shader log length
        int infoLogLength = 0;
        int maxLength = infoLogLength;
        
        //Get info string length
        glGetShaderiv( shader, GL_INFO_LOG_LENGTH, &maxLength );
        
        //Allocate string
        char* infoLog = new char[ maxLength ];
        
        //Get info log
        glGetShaderInfoLog( shader, maxLength, &infoLogLength, infoLog );
        if( infoLogLength > 0 )
        {
            //Print Log
            printf( "%s\n", infoLog );
        }

        //Deallocate string
        delete[] infoLog;
    }
    else
    {
        printf( "Name %d is not a shader\n", shader );
    }
}
VerticesIndicesObject::VerticesIndicesObject(){

}
void VerticesIndicesObject::VerticesIndicesObjectInitMultiVAO(int Instances,std::vector<std::vector<float>> vertices,std::vector<std::vector<int>> indices,std::vector<GLuint> DrawingSetting,std::vector<std::vector<int>> NumberofElementsperVertex,std::vector<int> locationsCount,std::vector<std::vector<int>> ArrayPositionofLocations,std::vector<std::string> VAOName){
    VAO.resize(VAO.size() + Instances);
    VBO.resize(VBO.size() + Instances);
    EBO.resize(EBO.size() + Instances);
    glGenVertexArrays(Instances, &VAO[VAO.size() - Instances - 1]);
    glGenBuffers(Instances, &VBO[VBO.size() - Instances - 1]);
    glGenBuffers(Instances, &EBO[EBO.size() - Instances - 1]);
    for(int x = 0;x < Instances;x++){
        glBindVertexArray(VAO.size() - x);
        glBindBuffer(GL_ARRAY_BUFFER, VBO[x]);
        glBufferData(GL_ARRAY_BUFFER, vertices[x].size() * sizeof(float), vertices[x].data(), DrawingSetting[x]);

        //add ebo
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,EBO[x]);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices[x].size() * sizeof(int), indices[x].data(), DrawingSetting[x]);

        //I need to add customization
        int Offset = 0;
        for(int y = 0;y < locationsCount[x];y++){
            glVertexAttribPointer(x, ArrayPositionofLocations[x][y], GL_FLOAT, GL_FALSE, NumberofElementsperVertex[x][y] * sizeof(float), (void*)Offset);
            glEnableVertexAttribArray(x);
            Offset += NumberofElementsperVertex[x][y];
        }

        glBindVertexArray(0);
    }
}
//This one is fully fleshed with VAOName and stride fixed. Also Arrays don't work well so using vectors is safer. This is for single initiation. Multi-initiation will be made
void VerticesIndicesObject::VerticesIndicesObjectInit(std::vector<float> vertices,std::vector<int> indices,GLuint DrawingSetting,std::vector<int> NumberofElementsperVertex,int locationsCount,std::vector<int> ArrayPositionofLocations,std::string VAOName){
    GLuint vao, vbo, ebo;
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glGenBuffers(1, &ebo);
    VAO.push_back(vao);
    VBO.push_back(vbo);
    EBO.push_back(ebo);
    VAONames[VAOName] = VAO.size() - 1; 
    std::cout << "Zuruck" << std::endl;

    glBindVertexArray(VAO.back()); 
    glBindBuffer(GL_ARRAY_BUFFER, VBO.back());
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), DrawingSetting);
    std::cout << "Tag" << std::endl;

    //add ebo
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,EBO.back());
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(int), indices.data(), DrawingSetting);
    std::cout << "Obamna" << std::endl;

    //I need to add customization
    int Offset = 0;
    if (locationsCount > ArrayPositionofLocations.size() || locationsCount > NumberofElementsperVertex.size()) {
        std::cerr << "locationsCount out of bounds!" << std::endl;
        return;
    }
    int TotalNumberofElementsperVertex = 0;
    for(int f : NumberofElementsperVertex){
        TotalNumberofElementsperVertex += f;
    }
    std::cout << "Come face to face" << std::endl;
    for(int x = 0; x < locationsCount; x++){
        glVertexAttribPointer(x, ArrayPositionofLocations[x], GL_FLOAT, GL_FALSE, TotalNumberofElementsperVertex * sizeof(float), (void*)(Offset * sizeof(float)));
        glEnableVertexAttribArray(x);
        Offset += NumberofElementsperVertex[x];
    }
    std::cout << "Filling the darkness" << std::endl;
    glBindVertexArray(0);
}


VerticesIndicesObject::~VerticesIndicesObject(){   
    glDeleteVertexArrays(VAO.size(), VAO.data());
    glDeleteBuffers(VBO.size(), VBO.data());
    glDeleteBuffers(EBO.size(),EBO.data());
}