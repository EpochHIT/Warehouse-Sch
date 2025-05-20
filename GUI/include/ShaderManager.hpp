#pragma once

#include <string>
#include <unordered_map>
#include <GL/glew.h>
#include <glm/glm.hpp>
#include <SFML/Graphics.hpp>
#include <map>
#include <vector>

/**
 * @brief 着色器管理类
 * 用于加载和管理OpenGL着色器程序
 */
class ShaderManager
{
public:
    /**
     * @brief 获取单例实例
     * @return ShaderManager实例
     */
    static ShaderManager &getInstance();

    /**
     * @brief 加载着色器程序
     * @param vertexPath 顶点着色器文件路径
     * @param fragmentPath 片段着色器文件路径
     * @return 着色器程序ID
     */
    GLuint loadShader(const std::string &vertexPath, const std::string &fragmentPath);

    /**
     * @brief 获取着色器程序
     * @param vertexPath 顶点着色器文件路径
     * @param fragmentPath 片段着色器文件路径
     * @return 着色器程序ID
     */
    GLuint getShader(const std::string &vertexPath, const std::string &fragmentPath);

    /**
     * @brief 使用着色器程序
     * @param programId 着色器程序ID
     */
    void useShader(GLuint programId);

    /**
     * @brief 设置统一变量
     * @param programId 着色器程序ID
     * @param name 变量名
     * @param value 值
     */
    void setUniform(GLuint programId, const std::string &name, bool value);
    void setUniform(GLuint programId, const std::string &name, int value);
    void setUniform(GLuint programId, const std::string &name, float value);
    void setUniform(GLuint programId, const std::string &name, const glm::vec2 &value);
    void setUniform(GLuint programId, const std::string &name, const glm::vec3 &value);
    void setUniform(GLuint programId, const std::string &name, const glm::vec4 &value);
    void setUniform(GLuint programId, const std::string &name, const glm::mat4 &value);

    /**
     * @brief 清理所有着色器程序
     */
    void cleanup();

private:
    ShaderManager() = default;
    ~ShaderManager();

    // 禁止拷贝和赋值
    ShaderManager(const ShaderManager &) = delete;
    ShaderManager &operator=(const ShaderManager &) = delete;

    // 编译着色器
    GLuint compileShader(const std::string &source, GLenum type);

    // 着色器程序缓存
    std::unordered_map<std::string, GLuint> m_shaders;
};