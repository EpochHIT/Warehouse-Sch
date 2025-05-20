#include <GL/glew.h>
#include <SFML/Graphics.hpp>
#include <SFML/OpenGL.hpp>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <memory>
#include <iostream>

// 包含主项目的头文件
#include "../../../include/OpenGLRenderer.hpp"
#include "../../../include/SimulationView.hpp"

int main()
{
    // 创建窗口
    sf::ContextSettings settings;
    settings.depthBits = 24;
    settings.stencilBits = 8;
    settings.antialiasingLevel = 4;
    settings.majorVersion = 3;
    settings.minorVersion = 3;
    settings.attributeFlags = sf::ContextSettings::Core;

    sf::RenderWindow window(sf::VideoMode(1280, 720), "仿真测试", sf::Style::Default, settings);
    window.setVerticalSyncEnabled(true);

    // 初始化 GLEW
    if (glewInit() != GLEW_OK)
    {
        std::cerr << "Failed to initialize GLEW" << std::endl;
        return -1;
    }

    // 创建渲染器和视图
    auto renderer = std::make_unique<OpenGLRenderer>();
    auto view = std::make_unique<SimulationView>();

    // 初始化渲染器
    renderer->initialize(1280, 720);

    // 初始化视图
    sf::Font font;
    if (!font.loadFromFile("arial.ttf"))
    {
        std::cerr << "Failed to load font" << std::endl;
        return -1;
    }
    view->initialize(font, nullptr);

    // 设置相机位置
    glm::vec3 cameraPos(0.0f, 5.0f, 5.0f);
    glm::vec3 cameraTarget(0.0f, 0.0f, 0.0f);
    glm::vec3 up(0.0f, 1.0f, 0.0f);

    // 主循环
    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                window.close();
            }
            else if (event.type == sf::Event::Resized)
            {
                glViewport(0, 0, event.size.width, event.size.height);
            }
            else if (event.type == sf::Event::MouseWheelScrolled)
            {
                // 处理鼠标滚轮事件，调整相机距离
                cameraPos += glm::normalize(cameraPos - cameraTarget) * event.mouseWheelScroll.delta;
            }
        }

        // 处理鼠标拖动
        if (sf::Mouse::isButtonPressed(sf::Mouse::Left))
        {
            sf::Vector2i mousePos = sf::Mouse::getPosition(window);
            static sf::Vector2i lastMousePos = mousePos;
            if (lastMousePos != mousePos)
            {
                float dx = mousePos.x - lastMousePos.x;
                float dy = mousePos.y - lastMousePos.y;

                // 旋转相机
                glm::vec3 right = glm::normalize(glm::cross(cameraPos - cameraTarget, up));
                cameraPos = glm::rotate(glm::mat4(1.0f), dx * 0.01f, up) * glm::vec4(cameraPos - cameraTarget, 1.0f) + glm::vec4(cameraTarget, 0.0f);
                cameraPos = glm::rotate(glm::mat4(1.0f), dy * 0.01f, right) * glm::vec4(cameraPos - cameraTarget, 1.0f) + glm::vec4(cameraTarget, 0.0f);

                lastMousePos = mousePos;
            }
        }

        // 清除缓冲区
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);

        // 更新视图矩阵
        glm::mat4 viewMatrix = glm::lookAt(cameraPos, cameraTarget, up);
        glm::mat4 projectionMatrix = glm::perspective(glm::radians(45.0f),
                                                      static_cast<float>(window.getSize().x) / window.getSize().y, 0.1f, 100.0f);

        // 渲染场景
        renderer->render(window);
        view->renderWorld(window);

        // 显示渲染结果
        window.display();
    }

    return 0;
}