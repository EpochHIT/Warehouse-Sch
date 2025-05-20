#pragma once

#include <SFML/Graphics.hpp>
#include <GL/glew.h>
#include <glm/glm.hpp>
#include <memory>
#include <vector>
#include "DeviceState.hpp"
#include "VehicleState.hpp"

class OpenGLRenderer
{
public:
    OpenGLRenderer();
    ~OpenGLRenderer();

    bool initialize();
    void cleanup();

    void updateView(const glm::vec3 &center, float zoom);
    void render(sf::RenderTarget &target);

    void updateDevices(const std::vector<DeviceState> &devices);
    void updateVehicles(const std::vector<VehicleState> &vehicles);

private:
    // 视图参数
    glm::vec3 m_viewCenter;
    float m_zoom;

    // OpenGL状态
    GLuint m_vao;
    GLuint m_vbo;
    GLuint m_ebo;
    GLuint m_shaderProgram;

    // 资源
    std::vector<DeviceState> m_devices;
    std::vector<VehicleState> m_vehicles;

    // 辅助函数
    bool compileShader(const char *source, GLenum type, GLuint &shader);
    bool linkProgram(GLuint program);
    void setupBuffers();
    void renderDevices();
    void renderVehicles();
};