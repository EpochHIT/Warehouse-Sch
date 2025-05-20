#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <cmath>
#define M_PI 3.14159265358979323846
/**
 * @file WarehouseRenderTest.cpp
 * @brief 仓库渲染测试程序
 *
 * 该文件专门用于测试修复后的仓库渲染功能，验证仓库设备位置摆放是否正确
 */

// 设备类型枚举
enum class DeviceType
{
    INPUT_STATION,   // 入库口
    OUTPUT_STATION,  // 出库口
    STORAGE_STATION, // 仓储区
    WORK_STATION     // 工作站
};

// 设备状态枚举
enum class DeviceStatus
{
    IDLE, // 空闲
    BUSY, // 忙碌
    FAULT // 故障
};

// 简化的设备状态结构体
struct SimpleDevice
{
    int id;              // 设备ID
    DeviceType type;     // 设备类型
    DeviceStatus status; // 设备状态
    float trackPosition; // 轨道位置（毫米）
    bool isTopSide;      // 是否在轨道上方

    SimpleDevice(int _id, DeviceType _type, float _pos, bool _top)
        : id(_id), type(_type), status(DeviceStatus::IDLE),
          trackPosition(_pos), isTopSide(_top) {}
};

// 仓库渲染器
class WarehouseRenderer
{
private:
    sf::Font m_font;

    // 设备样式
    sf::Color m_inputColor{60, 180, 75};    // 入库口颜色
    sf::Color m_outputColor{230, 126, 34};  // 出库口颜色
    sf::Color m_storageColor{70, 130, 180}; // 仓储区颜色
    sf::Color m_workColor{120, 120, 120};   // 工作站颜色
    sf::Color m_busyColor{200, 50, 50};     // 忙碌状态颜色
    sf::Color m_faultColor{200, 50, 200};   // 故障状态颜色

    float m_deviceWidth = 60.0f;  // 设备宽度(像素)
    float m_deviceHeight = 80.0f; // 设备高度(像素)
    float m_deviceDepth = 50.0f;  // 设备深度(像素)

    // 轨道参数
    float m_trackWidth = 12.0f;       // 轨道宽度（像素）
    float m_straightLength = 2000.0f; // 直道长度（像素）
    float m_radius = 125.0f;          // 弯道半径（像素）

public:
    WarehouseRenderer()
    {
        // 加载字体
        if (!m_font.loadFromFile("GUI/resources/fonts/Arial.ttf"))
        {
            std::cerr << "警告：无法加载字体文件" << std::endl;
        }
    }

    // 绘制单个设备
    void drawDevice(sf::RenderTarget &target, const SimpleDevice &device, bool showDetails = true)
    {
        // 计算设备位置
        float x, y;
        calculateDevicePosition(device.trackPosition, device.isTopSide, x, y);

        // 创建设备形状
        sf::RectangleShape deviceShape;
        deviceShape.setSize(sf::Vector2f(m_deviceWidth, m_deviceHeight));
        deviceShape.setOrigin(m_deviceWidth / 2.0f, m_deviceHeight / 2.0f);
        deviceShape.setPosition(x, y);

        // 根据设备类型和状态设置颜色
        sf::Color deviceColor;
        switch (device.type)
        {
        case DeviceType::INPUT_STATION:
            deviceColor = m_inputColor;
            break;
        case DeviceType::OUTPUT_STATION:
            deviceColor = m_outputColor;
            break;
        case DeviceType::STORAGE_STATION:
            deviceColor = m_storageColor;
            break;
        case DeviceType::WORK_STATION:
            deviceColor = m_workColor;
            break;
        }

        // 根据状态调整颜色
        if (device.status == DeviceStatus::BUSY)
        {
            deviceColor = m_busyColor;
        }
        else if (device.status == DeviceStatus::FAULT)
        {
            deviceColor = m_faultColor;
        }

        deviceShape.setFillColor(deviceColor);

        // 绘制设备
        target.draw(deviceShape);

        // 显示设备ID
        if (showDetails && m_font.getInfo().family != "")
        {
            sf::Text idText;
            idText.setFont(m_font);
            idText.setString(std::to_string(device.id));
            idText.setCharacterSize(16);
            idText.setFillColor(sf::Color::White);

            // 居中文本
            sf::FloatRect textBounds = idText.getLocalBounds();
            idText.setOrigin(textBounds.width / 2.0f, textBounds.height / 2.0f);
            idText.setPosition(x, y);

            target.draw(idText);
        }
    }

    // 计算设备在轨道上的位置
    void calculateDevicePosition(float trackPosition, bool isTopSide, float &x, float &y)
    {
        // 计算轨道尺寸
        float trackPerimeter = 2 * m_straightLength + 2 * M_PI * m_radius;

        // 规范化到轨道周长内
        trackPosition = fmod(trackPosition, trackPerimeter);
        if (trackPosition < 0)
            trackPosition += trackPerimeter;

        // 计算轨道位置
        float offset = m_trackWidth / 2.0f + m_deviceHeight / 2.0f;
        offset = isTopSide ? -offset : offset; // 上/下侧偏移

        // 计算轨道坐标
        if (trackPosition < m_straightLength)
        {
            // 上方直线段
            x = -m_straightLength / 2.0f + trackPosition;
            y = -m_straightLength / 2.0f - m_radius + offset;
        }
        else if (trackPosition < m_straightLength + M_PI * m_radius / 2.0f)
        {
            // 右上弯道
            float angle = (trackPosition - m_straightLength) / m_radius;
            x = m_straightLength / 2.0f + m_radius * cos(angle + M_PI * 3.0f / 2.0f);
            y = -m_straightLength / 2.0f + m_radius * sin(angle + M_PI * 3.0f / 2.0f);
            y += offset;
        }
        else if (trackPosition < 2 * m_straightLength + M_PI * m_radius / 2.0f)
        {
            // 右侧直线段
            float pos = trackPosition - (m_straightLength + M_PI * m_radius / 2.0f);
            x = m_straightLength / 2.0f + m_radius;
            y = -m_straightLength / 2.0f + pos;

            // 在右侧，偏移方向调整
            offset = isTopSide ? -m_deviceWidth / 2.0f - m_trackWidth / 2.0f : m_deviceWidth / 2.0f + m_trackWidth / 2.0f;
            x += offset;
        }
        else if (trackPosition < 2 * m_straightLength + M_PI * m_radius)
        {
            // 右下弯道
            float angle = (trackPosition - (2 * m_straightLength + M_PI * m_radius / 2.0f)) / m_radius;
            x = m_straightLength / 2.0f + m_radius * cos(angle);
            y = m_straightLength / 2.0f + m_radius * sin(angle);
            y += offset;
        }
        // 剩余部分的位置计算省略，测试时主要关注上方位置
    }

    // 绘制整个轨道轮廓（用于参考）
    void drawTrackOutline(sf::RenderTarget &target)
    {
        sf::VertexArray trackLines(sf::LinesStrip);

        // 上方直线段
        trackLines.append(sf::Vertex(sf::Vector2f(-m_straightLength / 2.0f, -m_straightLength / 2.0f - m_radius), sf::Color(100, 100, 100)));
        trackLines.append(sf::Vertex(sf::Vector2f(m_straightLength / 2.0f, -m_straightLength / 2.0f - m_radius), sf::Color(100, 100, 100)));

        // 右上弯道（简化为直线）
        trackLines.append(sf::Vertex(sf::Vector2f(m_straightLength / 2.0f + m_radius, -m_straightLength / 2.0f), sf::Color(100, 100, 100)));

        // 右侧直线段
        trackLines.append(sf::Vertex(sf::Vector2f(m_straightLength / 2.0f + m_radius, m_straightLength / 2.0f), sf::Color(100, 100, 100)));

        // 右下弯道（简化为直线）
        trackLines.append(sf::Vertex(sf::Vector2f(m_straightLength / 2.0f, m_straightLength / 2.0f + m_radius), sf::Color(100, 100, 100)));

        // 下方直线段
        trackLines.append(sf::Vertex(sf::Vector2f(-m_straightLength / 2.0f, m_straightLength / 2.0f + m_radius), sf::Color(100, 100, 100)));

        // 左下弯道（简化为直线）
        trackLines.append(sf::Vertex(sf::Vector2f(-m_straightLength / 2.0f - m_radius, m_straightLength / 2.0f), sf::Color(100, 100, 100)));

        // 左侧直线段
        trackLines.append(sf::Vertex(sf::Vector2f(-m_straightLength / 2.0f - m_radius, -m_straightLength / 2.0f), sf::Color(100, 100, 100)));

        // 左上弯道（简化为直线）
        trackLines.append(sf::Vertex(sf::Vector2f(-m_straightLength / 2.0f, -m_straightLength / 2.0f - m_radius), sf::Color(100, 100, 100)));

        target.draw(trackLines);
    }
};

// 测试应用程序
class TestApplication
{
private:
    sf::RenderWindow m_window;
    sf::View m_view;
    WarehouseRenderer m_warehouseRenderer;
    std::vector<SimpleDevice> m_devices;
    sf::Font m_font;

    float m_zoom;
    sf::Vector2f m_viewCenter;

public:
    TestApplication() : m_window(sf::VideoMode(1280, 720), "仓库渲染测试", sf::Style::Default),
                        m_zoom(1.0f),
                        m_viewCenter(0.0f, 0.0f)
    {
        // 初始化视图
        m_view = m_window.getDefaultView();

        // 加载字体
        if (!m_font.loadFromFile("GUI/resources/fonts/Arial.ttf"))
        {
            std::cerr << "警告：无法加载字体文件" << std::endl;
        }

        // 创建测试设备
        createTestDevices();
    }

    void createTestDevices()
    {
        // 计算轨道周长（像素）
        float straightLength = 2000.0f; // 像素（对应40000mm）
        float radius = 125.0f;          // 像素（对应2500mm）
        float perimeter = 2 * straightLength + 2 * M_PI * radius;

        // 上方12个设备：按规范均匀分布
        float segmentLength = straightLength / 12.0f;
        for (int i = 0; i < 12; ++i)
        {
            float position = segmentLength / 2.0f + i * segmentLength;
            DeviceType type = (i % 2 == 0) ? DeviceType::INPUT_STATION : DeviceType::OUTPUT_STATION;
            m_devices.emplace_back(i + 1, type, position, true);
        }

        // 下方6个设备：按规范均匀分布
        segmentLength = straightLength / 6.0f;
        for (int i = 0; i < 6; ++i)
        {
            float position = straightLength + M_PI * radius + segmentLength / 2.0f + i * segmentLength;
            DeviceType type = DeviceType::STORAGE_STATION;
            m_devices.emplace_back(i + 13, type, position, false);
        }
    }

    void run()
    {
        while (m_window.isOpen())
        {
            handleEvents();
            render();
        }
    }

    void handleEvents()
    {
        sf::Event event;
        while (m_window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                m_window.close();
            }
            else if (event.type == sf::Event::KeyPressed)
            {
                if (event.key.code == sf::Keyboard::R)
                {
                    // 重置视图
                    m_viewCenter = sf::Vector2f(0.0f, 0.0f);
                    m_zoom = 1.0f;
                    m_view = m_window.getDefaultView();
                }
            }
            else if (event.type == sf::Event::MouseWheelScrolled)
            {
                // 缩放视图
                if (event.mouseWheelScroll.delta > 0)
                {
                    m_zoom *= 1.1f;
                }
                else if (event.mouseWheelScroll.delta < 0)
                {
                    m_zoom *= 0.9f;
                }
                m_zoom = std::max(0.2f, std::min(m_zoom, 5.0f));

                m_view.setSize(m_window.getDefaultView().getSize());
                m_view.zoom(1.0f / m_zoom);
            }
        }
    }

    void render()
    {
        m_window.clear(sf::Color(40, 40, 40));

        // 应用当前视图
        m_window.setView(m_view);

        // 绘制轨道参考线
        m_warehouseRenderer.drawTrackOutline(m_window);

        // 绘制所有设备
        for (const auto &device : m_devices)
        {
            m_warehouseRenderer.drawDevice(m_window, device);
        }

        // 切换回默认视图以绘制UI
        m_window.setView(m_window.getDefaultView());

        // 绘制信息
        drawInformation();

        m_window.display();
    }

    void drawInformation()
    {
        if (m_font.getInfo().family == "")
        {
            return;
        }

        sf::Text infoText;
        infoText.setFont(m_font);
        infoText.setCharacterSize(16);
        infoText.setFillColor(sf::Color::White);

        std::string info = "仓库渲染测试\n" +
                           std::string("上方设备：12个（按规范分布）\n") +
                           std::string("下方设备：6个（按规范分布）\n") +
                           std::string("缩放级别: ") + std::to_string(m_zoom) + "x\n" +
                           std::string("R键：重置视图  鼠标滚轮：缩放");

        infoText.setString(info);
        infoText.setPosition(10.0f, 10.0f);

        // 绘制背景
        sf::FloatRect textBounds = infoText.getLocalBounds();
        sf::RectangleShape background;
        background.setSize(sf::Vector2f(textBounds.width + 20.0f, textBounds.height + 30.0f));
        background.setFillColor(sf::Color(0, 0, 0, 128));
        background.setPosition(5.0f, 5.0f);

        m_window.draw(background);
        m_window.draw(infoText);
    }
};

int main()
{
    try
    {
        TestApplication app;
        app.run();
    }
    catch (const std::exception &e)
    {
        std::cerr << "程序出现异常: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}