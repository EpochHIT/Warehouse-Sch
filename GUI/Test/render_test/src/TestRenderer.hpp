#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>
#include <glm/glm.hpp>
#include "Model.hpp"

class ShaderManager;
class TextureManager;
class ModelGenerator;

class TestRenderer
{
public:
    TestRenderer();
    ~TestRenderer();

    void initialize(int width, int height);
    void cleanup();

    void updateView(const sf::Vector2f &center, float zoom);
    void render(sf::RenderTarget &target);

    // 测试方法
    void testTextureLoading();
    void testLighting();
    void testModelRendering();
    void testCameraControl();

private:
    bool m_initialized;
    sf::Vector2f m_viewCenter;
    float m_zoomLevel;

    std::unique_ptr<ShaderManager> m_shaderManager;
    std::unique_ptr<TextureManager> m_textureManager;
    std::unique_ptr<ModelGenerator> m_modelGenerator;

    // 测试用模型
    std::unique_ptr<Model> m_testCube;
    std::unique_ptr<Model> m_testSphere;
    std::unique_ptr<Model> m_testPlane;

    // 测试用纹理
    GLuint m_testTexture1;
    GLuint m_testTexture2;

    // 测试用光照参数
    glm::vec3 m_lightPos;
    glm::vec3 m_lightColor;
    float m_ambientStrength;
};