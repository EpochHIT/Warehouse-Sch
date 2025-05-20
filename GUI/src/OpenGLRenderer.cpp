#include "OpenGLRenderer.hpp"
#include "ModelGenerator.hpp"
#include "TextureManager.hpp"
#include "ShaderManager.hpp"
#include <GL/glew.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <SFML/Graphics.hpp>
#include <iostream>

// 顶点着色器源码
const char *vertexShaderSource = R"(
    #version 330 core
    layout (location = 0) in vec3 aPos;
    layout (location = 1) in vec3 aNormal;
    layout (location = 2) in vec2 aTexCoord;

    out vec3 FragPos;
    out vec3 Normal;
    out vec2 TexCoord;

    uniform mat4 model;
    uniform mat4 view;
    uniform mat4 projection;

    void main()
    {
        FragPos = vec3(model * vec4(aPos, 1.0));
        Normal = mat3(transpose(inverse(model))) * aNormal;
        TexCoord = aTexCoord;
        gl_Position = projection * view * vec4(FragPos, 1.0);
    }
)";

// 片段着色器源码
const char *fragmentShaderSource = R"(
    #version 330 core
    out vec4 FragColor;

    in vec3 FragPos;
    in vec3 Normal;
    in vec2 TexCoord;

    uniform vec3 lightPos;
    uniform vec3 lightColor;
    uniform vec3 objectColor;
    uniform float ambientStrength;

    void main()
    {
        // 环境光
        vec3 ambient = ambientStrength * lightColor;

        // 漫反射
        vec3 norm = normalize(Normal);
        vec3 lightDir = normalize(lightPos - FragPos);
        float diff = max(dot(norm, lightDir), 0.0);
        vec3 diffuse = diff * lightColor;

        // 合并结果
        vec3 result = (ambient + diffuse) * objectColor;
        FragColor = vec4(result, 1.0);
    }
)";

OpenGLRenderer::OpenGLRenderer()
    : m_shaderManager(std::make_unique<ShaderManager>()), m_textureManager(std::make_unique<TextureManager>()), m_modelGenerator(std::make_unique<ModelGenerator>())
{
}

OpenGLRenderer::~OpenGLRenderer() = default;

void OpenGLRenderer::initialize(int width, int height)
{
    // 初始化GLEW
    if (glewInit() != GLEW_OK)
    {
        std::cerr << "Failed to initialize GLEW" << std::endl;
        return;
    }

    // 加载着色器
    m_shaderManager->loadShader("basic", "../shaders/basic.vert", "../shaders/basic.frag");

    // 加载纹理
    GLuint trackTexture = m_textureManager->loadTexture("../textures/track.png");
    GLuint inputStationTexture = m_textureManager->loadTexture("../textures/input_station.png");
    GLuint outputStationTexture = m_textureManager->loadTexture("../textures/output_station.png");
    GLuint warehouseTexture = m_textureManager->loadTexture("../textures/warehouse.png");
    GLuint vehicleTexture = m_textureManager->loadTexture("../textures/vehicle.png");

    // 生成模型
    m_trackModel = m_modelGenerator->generateTrack(100.0f, 10.0f, 1.0f);
    m_trackModel->setTexture("track");
    m_inputStationModel = m_modelGenerator->generateInputStation(10.0f, 5.0f, 5.0f);
    m_inputStationModel->setTexture("input_station");
    m_outputStationModel = m_modelGenerator->generateOutputStation(10.0f, 5.0f, 5.0f);
    m_outputStationModel->setTexture("output_station");
    m_warehouseModel = m_modelGenerator->generateWarehouse(20.0f, 10.0f, 10.0f);
    m_warehouseModel->setTexture("warehouse");
    m_vehicleModel = m_modelGenerator->generateVehicle(5.0f, 2.0f, 2.0f);
    m_vehicleModel->setTexture("vehicle");
}

void OpenGLRenderer::render(sf::RenderTarget &target)
{
    // 获取着色器程序
    GLuint programId = m_shaderManager->getShader("basic", "basic");

    // 设置视图和投影矩阵
    glm::mat4 view = glm::lookAt(
        glm::vec3(0.0f, 50.0f, 50.0f),
        glm::vec3(0.0f, 0.0f, 0.0f),
        glm::vec3(0.0f, 1.0f, 0.0f));

    glm::mat4 projection = glm::perspective(
        glm::radians(45.0f),
        static_cast<float>(target.getSize().x) / static_cast<float>(target.getSize().y),
        0.1f,
        1000.0f);

    // 设置着色器uniform变量
    glUseProgram(programId);
    glUniformMatrix4fv(glGetUniformLocation(programId, "view"), 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(glGetUniformLocation(programId, "projection"), 1, GL_FALSE, glm::value_ptr(projection));

    // 渲染轨道
    glm::mat4 model = glm::mat4(1.0f);
    glUniformMatrix4fv(glGetUniformLocation(programId, "model"), 1, GL_FALSE, glm::value_ptr(model));
    m_trackModel->render(programId);

    // 渲染设备
    for (const auto &device : m_devices)
    {
        model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(device.position.x, device.position.y, 0.0f));
        model = glm::rotate(model, device.rotation, glm::vec3(0.0f, 0.0f, 1.0f));

        glUniformMatrix4fv(glGetUniformLocation(programId, "model"), 1, GL_FALSE, glm::value_ptr(model));

        switch (device.type)
        {
        case DeviceType::InputStation:
            m_inputStationModel->render(programId);
            break;
        case DeviceType::OutputStation:
            m_outputStationModel->render(programId);
            break;
        case DeviceType::Warehouse:
            m_warehouseModel->render(programId);
            break;
        }
    }

    // 渲染车辆
    for (const auto &vehicle : m_vehicles)
    {
        model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(vehicle.position.x, vehicle.position.y, 0.0f));
        model = glm::rotate(model, vehicle.rotation, glm::vec3(0.0f, 0.0f, 1.0f));

        glUniformMatrix4fv(glGetUniformLocation(programId, "model"), 1, GL_FALSE, glm::value_ptr(model));
        m_vehicleModel->render(programId);
    }
}

void OpenGLRenderer::updateDeviceStates(const std::vector<DeviceState> &devices)
{
    m_devices = devices;
}

void OpenGLRenderer::updateVehicleStates(const std::vector<VehicleState> &vehicles)
{
    m_vehicles = vehicles;
}