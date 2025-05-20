#pragma once

#include <string>
#include <unordered_map>
#include <GL/glew.h>

/**
 * @brief 纹理管理类
 * 用于加载和管理OpenGL纹理
 */
class TextureManager
{
public:
    /**
     * @brief 获取单例实例
     * @return TextureManager实例
     */
    static TextureManager &getInstance();

    /**
     * @brief 加载纹理
     * @param path 纹理文件路径
     * @return 纹理ID
     */
    GLuint loadTexture(const std::string &path);

    /**
     * @brief 获取纹理
     * @param path 纹理文件路径
     * @return 纹理ID
     */
    GLuint getTexture(const std::string &path);

    /**
     * @brief 绑定纹理
     * @param textureId 纹理ID
     * @param unit 纹理单元
     */
    void bindTexture(GLuint textureId, GLuint unit = 0);

    /**
     * @brief 清理所有纹理
     */
    void cleanup();

private:
    TextureManager() = default;
    ~TextureManager();

    // 禁止拷贝和赋值
    TextureManager(const TextureManager &) = delete;
    TextureManager &operator=(const TextureManager &) = delete;

    // 纹理缓存
    std::unordered_map<std::string, GLuint> m_textures;
};