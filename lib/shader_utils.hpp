#pragma once
#include <glad/glad.h>
#include <string>

class ShaderUtils {
public:
    /**
     * @brief Reads shader source code from a file
     * @param filepath Path to the shader file
     * @return Shader source code as string, empty string on failure
     */
    static std::string readShaderFile(const std::string& filepath);

    /**
     * @brief Checks if a shader compiled successfully
     * @param shader Shader object ID
     * @param type Shader type name (for error messages)
     * @return true if compilation succeeded, false otherwise
     */
    static bool checkShaderCompileErrors(GLuint shader, const std::string& type);

    /**
     * @brief Checks if a shader program linked successfully
     * @param program Shader program ID
     * @return true if linking succeeded, false otherwise
     */
    static bool checkProgramLinkErrors(GLuint program);

    /**
     * @brief Compiles a shader from source code
     * @param source Shader source code
     * @param type Shader type (GL_VERTEX_SHADER, GL_FRAGMENT_SHADER, etc.)
     * @return Compiled shader ID, 0 on failure
     */
    static GLuint compileShader(const std::string& source, GLenum type);

    /**
     * @brief Creates and links a shader program from vertex and fragment shaders
     * @param vertexPath Path to vertex shader file
     * @param fragmentPath Path to fragment shader file
     * @return Linked shader program ID, 0 on failure
     */
    static GLuint loadShaderProgram(const std::string& vertexPath, const std::string& fragmentPath);

    /**
     * @brief Deletes a shader program and frees resources
     * @param program Shader program ID
     */
    static void deleteShaderProgram(GLuint program);
};
