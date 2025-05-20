/**
 * @file main.cpp
 * @brief 物流仓库仿真系统的主入口程序
 * @author GitHub Copilot
 * @date 2025-05-19
 */

#include <SFML/Graphics.hpp>
#include <SFML/OpenGL.hpp>
#include <GL/glew.h>
#include <iostream>
#include <memory>
#include "SimulationView.hpp"
#include "RealSimulationInterface.hpp"

/**
 * @brief 程序主函数
 * @return 程序退出码
 */
int main()
{
    // 创建窗口
    sf::RenderWindow window(sf::VideoMode(1280, 720), "仓库模拟系统", sf::Style::Default, sf::ContextSettings(32));
    window.setVerticalSyncEnabled(true);
    window.setActive(true);

    // 初始化GLEW
    if (glewInit() != GLEW_OK)
    {
        std::cerr << "GLEW初始化失败" << std::endl;
        return -1;
    }

    // 创建模拟接口
    auto simInterface = std::make_shared<RealSimulationInterface>();

    // 创建模拟视图
    SimulationView view(window, simInterface);
    if (!view.initialize())
    {
        std::cerr << "视图初始化失败" << std::endl;
        return -1;
    }

    // 主循环
    sf::Clock clock;
    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                window.close();
            }
            view.handleEvent(event);
        }

        // 更新
        float deltaTime = clock.restart().asSeconds();
        view.update(deltaTime);

        // 渲染
        window.clear(sf::Color(50, 50, 50));
        view.render();
        window.display();
    }

    return 0;
}
