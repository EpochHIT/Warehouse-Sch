#include "BoundingBox.hpp"
#include <SFML/Graphics.hpp>
#include <memory>
#include <iostream>

/**
 * @brief 边界盒布局系统示例程序
 *
 * 本示例展示如何使用边界盒系统创建灵活的UI布局，
 * 包括百分比尺寸、固定尺寸、嵌套布局和对齐等功能。
 */
int main()
{
    // 创建SFML窗口
    sf::RenderWindow window(sf::VideoMode(800, 600), "仓储仿真系统 - 布局示例");
    window.setFramerateLimit(60);

    // 创建根边界盒（占满整个窗口）
    auto rootBox = std::make_shared<WarehouseUI::BoundingBox>(
        sf::Vector2f(0, 0),
        sf::Vector2f(800, 600),
        WarehouseUI::Alignment::TopLeft);

    // 创建顶部导航栏（宽度100%，高度固定60px）
    auto navBar = std::make_shared<WarehouseUI::BoundingBox>(
        WarehouseUI::SizeDefinition::Fixed(0),
        WarehouseUI::SizeDefinition::Fixed(0),
        WarehouseUI::SizeDefinition::Percent(100),
        WarehouseUI::SizeDefinition::Fixed(60));

    // 创建左侧面板（宽度20%，高度为剩余空间）
    auto leftPanel = std::make_shared<WarehouseUI::BoundingBox>(
        WarehouseUI::SizeDefinition::Fixed(0),
        WarehouseUI::SizeDefinition::Fixed(60), // 在导航栏下方
        WarehouseUI::SizeDefinition::Percent(20),
        WarehouseUI::SizeDefinition::Percent(100 - 60.0f / 6.0f) // 减去导航栏高度的百分比
    );

    // 创建主内容区域（右侧）
    auto mainContent = std::make_shared<WarehouseUI::BoundingBox>(
        WarehouseUI::SizeDefinition::Percent(20), // 在左侧面板右侧
        WarehouseUI::SizeDefinition::Fixed(60),   // 在导航栏下方
        WarehouseUI::SizeDefinition::Percent(80),
        WarehouseUI::SizeDefinition::Percent(100 - 60.0f / 6.0f));

    // 在主内容区域中添加几个居中的盒子
    auto centerBox = std::make_shared<WarehouseUI::BoundingBox>(
        WarehouseUI::SizeDefinition::Percent(10),
        WarehouseUI::SizeDefinition::Percent(10),
        WarehouseUI::SizeDefinition::Percent(80),
        WarehouseUI::SizeDefinition::Percent(80),
        WarehouseUI::Alignment::Center);

    // 在中央区域添加四个均匀分布的小盒子
    auto topLeftBox = std::make_shared<WarehouseUI::BoundingBox>(
        WarehouseUI::SizeDefinition::Percent(5),
        WarehouseUI::SizeDefinition::Percent(5),
        WarehouseUI::SizeDefinition::Percent(40),
        WarehouseUI::SizeDefinition::Percent(40),
        WarehouseUI::Alignment::TopLeft);

    auto topRightBox = std::make_shared<WarehouseUI::BoundingBox>(
        WarehouseUI::SizeDefinition::Percent(55),
        WarehouseUI::SizeDefinition::Percent(5),
        WarehouseUI::SizeDefinition::Percent(40),
        WarehouseUI::SizeDefinition::Percent(40),
        WarehouseUI::Alignment::TopRight);

    auto bottomLeftBox = std::make_shared<WarehouseUI::BoundingBox>(
        WarehouseUI::SizeDefinition::Percent(5),
        WarehouseUI::SizeDefinition::Percent(55),
        WarehouseUI::SizeDefinition::Percent(40),
        WarehouseUI::SizeDefinition::Percent(40),
        WarehouseUI::Alignment::BottomLeft);

    auto bottomRightBox = std::make_shared<WarehouseUI::BoundingBox>(
        WarehouseUI::SizeDefinition::Percent(55),
        WarehouseUI::SizeDefinition::Percent(55),
        WarehouseUI::SizeDefinition::Percent(40),
        WarehouseUI::SizeDefinition::Percent(40),
        WarehouseUI::Alignment::BottomRight);

    // 为每个盒子设置点击回调
    navBar->setClickCallback([]()
                             { std::cout << "导航栏被点击!" << std::endl; });

    leftPanel->setClickCallback([]()
                                { std::cout << "左侧面板被点击!" << std::endl; });

    centerBox->setClickCallback([]()
                                { std::cout << "中央区域被点击!" << std::endl; });

    topLeftBox->setClickCallback([]()
                                 { std::cout << "左上方盒子被点击!" << std::endl; });

    topRightBox->setClickCallback([]()
                                  { std::cout << "右上方盒子被点击!" << std::endl; });

    bottomLeftBox->setClickCallback([]()
                                    { std::cout << "左下方盒子被点击!" << std::endl; });

    bottomRightBox->setClickCallback([]()
                                     { std::cout << "右下方盒子被点击!" << std::endl; });

    // 构建布局层次
    rootBox->addChild(navBar);
    rootBox->addChild(leftPanel);
    rootBox->addChild(mainContent);
    mainContent->addChild(centerBox);
    centerBox->addChild(topLeftBox);
    centerBox->addChild(topRightBox);
    centerBox->addChild(bottomLeftBox);
    centerBox->addChild(bottomRightBox);

    // 为窗口调整大小准备
    auto resizeView = [&](sf::Vector2f size)
    {
        rootBox->setSize(size);
    };

    // 创建填充颜色
    sf::RectangleShape navBarFill(sf::Vector2f(1, 1));
    navBarFill.setFillColor(sf::Color(50, 50, 70));

    sf::RectangleShape leftPanelFill(sf::Vector2f(1, 1));
    leftPanelFill.setFillColor(sf::Color(60, 60, 80));

    sf::RectangleShape mainContentFill(sf::Vector2f(1, 1));
    mainContentFill.setFillColor(sf::Color(70, 70, 90));

    sf::RectangleShape centerBoxFill(sf::Vector2f(1, 1));
    centerBoxFill.setFillColor(sf::Color(80, 80, 100));

    sf::RectangleShape topLeftFill(sf::Vector2f(1, 1));
    topLeftFill.setFillColor(sf::Color(90, 60, 60));

    sf::RectangleShape topRightFill(sf::Vector2f(1, 1));
    topRightFill.setFillColor(sf::Color(60, 90, 60));

    sf::RectangleShape bottomLeftFill(sf::Vector2f(1, 1));
    bottomLeftFill.setFillColor(sf::Color(60, 60, 90));

    sf::RectangleShape bottomRightFill(sf::Vector2f(1, 1));
    bottomRightFill.setFillColor(sf::Color(90, 90, 60));

    // 创建字体和文本
    sf::Font font;
    if (!font.loadFromFile("resources/fonts/arial.ttf"))
    {
        std::cerr << "无法加载字体文件!" << std::endl;
        // 继续使用默认字体
    }

    sf::Text titleText("仓储仿真系统", font, 24);
    titleText.setFillColor(sf::Color::White);

    sf::Text leftPanelText("控制面板", font, 18);
    leftPanelText.setFillColor(sf::Color::White);

    sf::Text mainContentText("主视图", font, 18);
    mainContentText.setFillColor(sf::Color::White);

    // 主循环
    bool debugMode = true;
    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            // 处理窗口关闭事件
            if (event.type == sf::Event::Closed)
            {
                window.close();
            }
            // 处理窗口大小调整
            else if (event.type == sf::Event::Resized)
            {
                sf::FloatRect visibleArea(0, 0, event.size.width, event.size.height);
                window.setView(sf::View(visibleArea));
                resizeView(sf::Vector2f(event.size.width, event.size.height));
            }
            // 处理鼠标点击
            else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
            {
                sf::Vector2f mousePos = window.mapPixelToCoords(sf::Vector2i(event.mouseButton.x, event.mouseButton.y));
                rootBox->handleClick(mousePos);
            }
            // 处理键盘事件，按D键切换调试模式
            else if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::D)
            {
                debugMode = !debugMode;
            }
        }

        // 清除窗口
        window.clear(sf::Color(30, 30, 30));

        // 绘制填充颜色
        navBarFill.setSize(navBar->getSize());
        navBarFill.setPosition(navBar->getPosition());
        window.draw(navBarFill);

        leftPanelFill.setSize(leftPanel->getSize());
        leftPanelFill.setPosition(leftPanel->getPosition());
        window.draw(leftPanelFill);

        mainContentFill.setSize(mainContent->getSize());
        mainContentFill.setPosition(mainContent->getPosition());
        window.draw(mainContentFill);

        centerBoxFill.setSize(centerBox->getSize());
        centerBoxFill.setPosition(centerBox->getPosition());
        window.draw(centerBoxFill);

        topLeftFill.setSize(topLeftBox->getSize());
        topLeftFill.setPosition(topLeftBox->getPosition());
        window.draw(topLeftFill);

        topRightFill.setSize(topRightBox->getSize());
        topRightFill.setPosition(topRightBox->getPosition());
        window.draw(topRightFill);

        bottomLeftFill.setSize(bottomLeftBox->getSize());
        bottomLeftFill.setPosition(bottomLeftBox->getPosition());
        window.draw(bottomLeftFill);

        bottomRightFill.setSize(bottomRightBox->getSize());
        bottomRightFill.setPosition(bottomRightBox->getPosition());
        window.draw(bottomRightFill);

        // 绘制文本
        titleText.setPosition(navBar->getPosition().x + 20, navBar->getPosition().y + navBar->getSize().y / 2 - 12);
        window.draw(titleText);

        leftPanelText.setPosition(leftPanel->getPosition().x + 20, leftPanel->getPosition().y + 20);
        window.draw(leftPanelText);

        mainContentText.setPosition(mainContent->getPosition().x + 20, mainContent->getPosition().y + 20);
        window.draw(mainContentText);

        // 在调试模式下绘制边界
        if (debugMode)
        {
            rootBox->draw(window, true);
        }

        // 显示窗口内容
        window.display();
    }

    return 0;
}