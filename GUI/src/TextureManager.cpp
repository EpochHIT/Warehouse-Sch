#include "TextureManager.hpp"
#include <iostream>

TextureManager &TextureManager::getInstance()
{
    static TextureManager instance;
    return instance;
}

TextureManager::~TextureManager()
{
    cleanup();
}

GLuint TextureManager::loadTexture(const std::string &path)
{
    // 检查纹理是否已加载
    auto it = m_textures.find(path);
    if (it != m_textures.end())
    {
        return it->second;
    }

    // 加载图像
    sf::Image image;
    if (!image.loadFromFile(path))
    {
        std::cerr << "Failed to load texture: " << path << std::endl;
        return 0;
    }

    // 创建OpenGL纹理
    GLuint textureId;
    glGenTextures(1, &textureId);
    glBindTexture(GL_TEXTURE_2D, textureId);

    // 设置纹理参数
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    // 上传纹理数据
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, image.getSize().x, image.getSize().y, 0,
                 GL_RGBA, GL_UNSIGNED_BYTE, image.getPixelsPtr());

    // 生成多级纹理
    glGenerateMipmap(GL_TEXTURE_2D);

    // 解绑纹理
    glBindTexture(GL_TEXTURE_2D, 0);

    // 缓存纹理ID
    m_textures[path] = textureId;

    return textureId;
}

GLuint TextureManager::getTexture(const std::string &path)
{
    auto it = m_textures.find(path);
    if (it != m_textures.end())
    {
        return it->second;
    }
    return loadTexture(path);
}

void TextureManager::bindTexture(GLuint textureId, GLuint unit)
{
    glActiveTexture(GL_TEXTURE0 + unit);
    glBindTexture(GL_TEXTURE_2D, textureId);
}

void TextureManager::cleanup()
{
    for (const auto &texture : m_textures)
    {
        glDeleteTextures(1, &texture.second);
    }
    m_textures.clear();
}