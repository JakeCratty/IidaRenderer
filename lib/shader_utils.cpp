#include "shader_utils.hpp"
#include <fstream>
#include <sstream>
#include <iostream>

std::string ShaderUtils::readShaderFile(const std::string& filepath) {
    std::ifstream file(filepath);
    if (!file.is_open()) {
        std::cerr << "Failed to open shader file: " << filepath << "\n";
        return "";
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

bool ShaderUtils::checkShaderCompileErrors(GLuint shader, const std::string& type) {
    GLint success;
    GLchar infoLog[1024];
    
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(shader, 1024, nullptr, infoLog);
        std::cerr << "ERROR::SHADER_COMPILATION_ERROR of type: " << type << "\n"
                  << infoLog 
                  << "\n -- --------------------------------------------------- -- \n";
        return false;
    }
    return true;
}

bool ShaderUtils::checkProgramLinkErrors(GLuint program) {
    GLint success;
    GLchar infoLog[1024];
    
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(program, 1024, nullptr, infoLog);
        std::cerr << "ERROR::PROGRAM_LINKING_ERROR\n"
                  << infoLog 
                  << "\n -- --------------------------------------------------- -- \n";
        return false;
    }
    return true;
}

GLuint ShaderUtils::compileShader(const std::string& source, GLenum type) {
    if (source.empty()) {
        std::cerr << "ERROR::SHADER::EMPTY_SOURCE\n";
        return 0;
    }

    GLuint shader = glCreateShader(type);
    const char* sourceCStr = source.c_str();
    
    glShaderSource(shader, 1, &sourceCStr, nullptr);
    glCompileShader(shader);

    // Determine shader type name for error reporting
    std::string typeName;
    switch (type) {
        case GL_VERTEX_SHADER:   typeName = "VERTEX"; break;
        case GL_FRAGMENT_SHADER: typeName = "FRAGMENT"; break;
        case GL_GEOMETRY_SHADER: typeName = "GEOMETRY"; break;
        default:                 typeName = "UNKNOWN"; break;
    }

    if (!checkShaderCompileErrors(shader, typeName)) {
        glDeleteShader(shader);
        return 0;
    }

    return shader;
}

GLuint ShaderUtils::loadShaderProgram(const std::string& vertexPath, const std::string& fragmentPath) {
    // Load shader source code from files
    std::string vertexSource = readShaderFile(vertexPath);
    std::string fragmentSource = readShaderFile(fragmentPath);

    if (vertexSource.empty() || fragmentSource.empty()) {
        std::cerr << "Failed to load shader files\n";
        return 0;
    }

    // Compile shaders
    GLuint vertexShader = compileShader(vertexSource, GL_VERTEX_SHADER);
    if (vertexShader == 0) {
        return 0;
    }

    GLuint fragmentShader = compileShader(fragmentSource, GL_FRAGMENT_SHADER);
    if (fragmentShader == 0) {
        return 0;
    }

    // Create and link shader program
    GLuint program = glCreateProgram();
    glAttachShader(program, vertexShader);
    glAttachShader(program, fragmentShader);
    glLinkProgram(program);

    // Check for linking errors
    if (!checkProgramLinkErrors(program)) {
        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
        glDeleteProgram(program);
        return 0;
    }

    // Delete shaders as they're linked into the program now and no longer needed
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    std::cout << "Shader program loaded successfully from:\n"
              << "  Vertex:   " << vertexPath << "\n"
              << "  Fragment: " << fragmentPath << "\n";

    return program;
}

void ShaderUtils::deleteShaderProgram(GLuint program) {
    if (program != 0) {
        glDeleteProgram(program);
    }
}
