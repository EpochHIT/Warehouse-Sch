#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <cmath>
#include <random>

// 定义M_PI（如果cmath没有提供）
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/**
 * @file VehicleTrackTest.cpp
 * @brief 车辆和轨道渲染测试程序
 *
 * 该文件专门用于测试修复后的车辆和轨道渲染功能
 * 验证轨道和车辆的几何计算、渲染尺寸是否符合规范
 */

// 测试专用配置
struct TestConfig
{
    // 轨道标准尺寸（毫米）
    static constexpr float TRACK_STRAIGHT_LENGTH_MM = 40000.0f; // 直道长度
    static constexpr float TRACK_CURVE_RADIUS_MM = 2500.0f;     // 弯道半径
    static constexpr float TRACK_WIDTH_MM = 1200.0f;            // 轨道宽度

    // 车辆标准尺寸（毫米）
    static constexpr float VEHICLE_LENGTH_MM = 2000.0f; // 车辆长度
    static constexpr float VEHICLE_WIDTH_MM = 800.0f;   // 车辆宽度

    // 转换因子
    static constexpr float MM_TO_PIXEL = 0.05f; // 毫米到像素的转换比例
};

// 简化的车辆状态
struct SimpleVehicle
{
    int id;              // 车辆ID
    float trackPosition; // 轨道位置（毫米）
    bool isLoaded;       // 是否载货

    SimpleVehicle(int _id, float _pos, bool _loaded)
        : id(_id), trackPosition(_pos), isLoaded(_loaded) {}
};

// 轨道渲染器
class TestTrackRenderer
{
private:
    sf::VertexArray m_trackInner;   // 轨道内侧线
    sf::VertexArray m_trackOuter;   // 轨道外侧线
    sf::VertexArray m_trackMarkers; // 轨道标记点

    float m_radius;         // 弯道半径（像素）
    float m_straightLength; // 直道长度（像素）
    float m_trackWidth;     // 轨道宽度（像素）
    float m_mmToPixel;      // 毫米到像素的转换比例

    // 轨道总长度（毫米）
    float m_totalTrackLength;

public:
    TestTrackRenderer()
        : m_trackInner(sf::LineStrip),
          m_trackOuter(sf::LineStrip),
          m_trackMarkers(sf::Points),
          m_mmToPixel(TestConfig::MM_TO_PIXEL),
          m_radius(TestConfig::TRACK_CURVE_RADIUS_MM * TestConfig::MM_TO_PIXEL),
          m_straightLength(TestConfig::TRACK_STRAIGHT_LENGTH_MM * TestConfig::MM_TO_PIXEL),
          m_trackWidth(TestConfig::TRACK_WIDTH_MM * TestConfig::MM_TO_PIXEL)
    {
        generateTrack();

        // 计算轨道总长度（毫米）
        m_totalTrackLength = 2 * TestConfig::TRACK_STRAIGHT_LENGTH_MM * 2 +
                             2 * M_PI * TestConfig::TRACK_CURVE_RADIUS_MM;
    }

    void generateTrack()
    {
        // 清除现有顶点
        m_trackInner.clear();
        m_trackOuter.clear();
        m_trackMarkers.clear();

        // 轨道外围尺寸
        float width = 2 * m_radius + m_straightLength * 2;
        float height = 2 * m_radius + m_straightLength;

        // 轨道中心
        float centerX = 0.0f;
        float centerY = 0.0f;

        // 添加轨道段点
        generateTrackPoints(centerX, centerY, width, height);

        // 添加标记点（每5米一个点）
        generateTrackMarkers(5000.0f);
    }

    void generateTrackPoints(float centerX, float centerY, float width, float height)
    {
        // 计算轨道内外侧偏移
        float innerOffset = m_trackWidth / 2.0f;
        float outerOffset = m_trackWidth / 2.0f;

        // 定义角点坐标
        float leftX = centerX - width / 2.0f;
        float rightX = centerX + width / 2.0f;
        float topY = centerY - height / 2.0f;
        float bottomY = centerY + height / 2.0f;

        // 定义弯道中心
        float topLeftCurveX = leftX + m_radius;
        float topLeftCurveY = topY + m_radius;

        float topRightCurveX = rightX - m_radius;
        float topRightCurveY = topY + m_radius;

        float bottomRightCurveX = rightX - m_radius;
        float bottomRightCurveY = bottomY - m_radius;

        float bottomLeftCurveX = leftX + m_radius;
        float bottomLeftCurveY = bottomY - m_radius;

        // 生成内侧轨道点
        // 左上角弯道
        addArcPoints(m_trackInner, topLeftCurveX, topLeftCurveY, m_radius - innerOffset, 180.0f, 270.0f, 20);

        // 上边直道
        m_trackInner.append(sf::Vertex(sf::Vector2f(topLeftCurveX, topY - innerOffset), sf::Color::White));
        m_trackInner.append(sf::Vertex(sf::Vector2f(topRightCurveX, topY - innerOffset), sf::Color::White));

        // 右上角弯道
        addArcPoints(m_trackInner, topRightCurveX, topRightCurveY, m_radius - innerOffset, 270.0f, 360.0f, 20);

        // 右边直道
        m_trackInner.append(sf::Vertex(sf::Vector2f(rightX + innerOffset, topRightCurveY), sf::Color::White));
        m_trackInner.append(sf::Vertex(sf::Vector2f(rightX + innerOffset, bottomRightCurveY), sf::Color::White));

        // 右下角弯道
        addArcPoints(m_trackInner, bottomRightCurveX, bottomRightCurveY, m_radius - innerOffset, 0.0f, 90.0f, 20);

        // 下边直道
        m_trackInner.append(sf::Vertex(sf::Vector2f(bottomRightCurveX, bottomY + innerOffset), sf::Color::White));
        m_trackInner.append(sf::Vertex(sf::Vector2f(bottomLeftCurveX, bottomY + innerOffset), sf::Color::White));

        // 左下角弯道
        addArcPoints(m_trackInner, bottomLeftCurveX, bottomLeftCurveY, m_radius - innerOffset, 90.0f, 180.0f, 20);

        // 左边直道
        m_trackInner.append(sf::Vertex(sf::Vector2f(leftX - innerOffset, bottomLeftCurveY), sf::Color::White));
        m_trackInner.append(sf::Vertex(sf::Vector2f(leftX - innerOffset, topLeftCurveY), sf::Color::White));

        // 闭合内侧轨道
        m_trackInner.append(sf::Vertex(m_trackInner[0].position, sf::Color::White));

        // 生成外侧轨道点 (类似于内侧，但半径增加trackWidth)
        // 左上角弯道
        addArcPoints(m_trackOuter, topLeftCurveX, topLeftCurveY, m_radius + outerOffset, 180.0f, 270.0f, 20);

        // 上边直道
        m_trackOuter.append(sf::Vertex(sf::Vector2f(topLeftCurveX, topY - outerOffset), sf::Color::White));
        m_trackOuter.append(sf::Vertex(sf::Vector2f(topRightCurveX, topY - outerOffset), sf::Color::White));

        // 右上角弯道
        addArcPoints(m_trackOuter, topRightCurveX, topRightCurveY, m_radius + outerOffset, 270.0f, 360.0f, 20);

        // 右边直道
        m_trackOuter.append(sf::Vertex(sf::Vector2f(rightX + outerOffset, topRightCurveY), sf::Color::White));
        m_trackOuter.append(sf::Vertex(sf::Vector2f(rightX + outerOffset, bottomRightCurveY), sf::Color::White));

        // 右下角弯道
        addArcPoints(m_trackOuter, bottomRightCurveX, bottomRightCurveY, m_radius + outerOffset, 0.0f, 90.0f, 20);

        // 下边直道
        m_trackOuter.append(sf::Vertex(sf::Vector2f(bottomRightCurveX, bottomY + outerOffset), sf::Color::White));
        m_trackOuter.append(sf::Vertex(sf::Vector2f(bottomLeftCurveX, bottomY + outerOffset), sf::Color::White));

        // 左下角弯道
        addArcPoints(m_trackOuter, bottomLeftCurveX, bottomLeftCurveY, m_radius + outerOffset, 90.0f, 180.0f, 20);

        // 左边直道
        m_trackOuter.append(sf::Vertex(sf::Vector2f(leftX - outerOffset, bottomLeftCurveY), sf::Color::White));
        m_trackOuter.append(sf::Vertex(sf::Vector2f(leftX - outerOffset, topLeftCurveY), sf::Color::White));

        // 闭合外侧轨道
        m_trackOuter.append(sf::Vertex(m_trackOuter[0].position, sf::Color::White));
    }

    void addArcPoints(sf::VertexArray &vertices, float cx, float cy, float r, float startAngle, float endAngle, int segments)
    {
        float angleStep = (endAngle - startAngle) * M_PI / 180.0f / segments;
        float angle = startAngle * M_PI / 180.0f;

        for (int i = 0; i <= segments; ++i)
        {
            float x = cx + r * cos(angle);
            float y = cy + r * sin(angle);
            vertices.append(sf::Vertex(sf::Vector2f(x, y), sf::Color::White));
            angle += angleStep;
        }
    }

    void generateTrackMarkers(float markerSpacing_mm)
    {
        float position = 0.0f;
        while (position < m_totalTrackLength)
        {
            sf::Vector2f point = calculatePositionOnTrack(position);
            sf::Vertex marker(point, sf::Color::Yellow);
            m_trackMarkers.append(marker);
            position += markerSpacing_mm;
        }
    }

    sf::Vector2f calculatePositionOnTrack(float position_mm)
    {
        // 确保位置在轨道长度范围内
        position_mm = fmod(position_mm, m_totalTrackLength);
        if (position_mm < 0)
            position_mm += m_totalTrackLength;

        // 转换为像素
        float position_px = position_mm * m_mmToPixel;

        // 计算轨道上的位置
        float centerPos = m_trackWidth / 2.0f; // 轨道中心位置

        // 轨道几何尺寸（像素）
        float straightLength_px = m_straightLength;
        float radius_px = m_radius;

        // 轨道段长度（像素）
        float topStraight = straightLength_px;
        float rightStraight = straightLength_px;
        float bottomStraight = straightLength_px;
        float leftStraight = straightLength_px;

        // 弯道段长度（像素）
        float arcLength = M_PI * radius_px / 2.0f; // 90度弯道长度

        // 轨道总长度（像素）
        float trackLength_px = 2 * (topStraight + bottomStraight) + 4 * arcLength;

        // 单个段的起始位置
        float segStart = 0.0f;
        float segEnd = topStraight;
        float x = 0.0f, y = 0.0f;

        // 计算在轨道哪个部分
        if (position_px >= segStart && position_px < segEnd)
        {
            // 上直道
            float segPos = position_px - segStart;
            x = -straightLength_px / 2.0f + radius_px + segPos;
            y = -straightLength_px / 2.0f - radius_px;
        }
        else
        {
            segStart = segEnd;
            segEnd += arcLength;

            if (position_px >= segStart && position_px < segEnd)
            {
                // 右上弯道
                float segPos = position_px - segStart;
                float angle = segPos / radius_px * 90.0f; // 角度（0-90）
                angle = (270.0f + angle) * M_PI / 180.0f; // 转换为弧度，从顶部开始

                x = straightLength_px / 2.0f + radius_px * cos(angle);
                y = -straightLength_px / 2.0f + radius_px + radius_px * sin(angle);
            }
            else
            {
                segStart = segEnd;
                segEnd += rightStraight;

                if (position_px >= segStart && position_px < segEnd)
                {
                    // 右直道
                    float segPos = position_px - segStart;
                    x = straightLength_px / 2.0f + radius_px;
                    y = -straightLength_px / 2.0f + radius_px + segPos;
                }
                else
                {
                    segStart = segEnd;
                    segEnd += arcLength;

                    if (position_px >= segStart && position_px < segEnd)
                    {
                        // 右下弯道
                        float segPos = position_px - segStart;
                        float angle = segPos / radius_px * 90.0f; // 角度（0-90）
                        angle = (0.0f + angle) * M_PI / 180.0f;   // 转换为弧度，从右侧开始

                        x = straightLength_px / 2.0f + radius_px * cos(angle);
                        y = straightLength_px / 2.0f + radius_px * sin(angle);
                    }
                    else
                    {
                        segStart = segEnd;
                        segEnd += bottomStraight;

                        if (position_px >= segStart && position_px < segEnd)
                        {
                            // 下直道
                            float segPos = position_px - segStart;
                            x = straightLength_px / 2.0f + radius_px - segPos;
                            y = straightLength_px / 2.0f + radius_px;
                        }
                        else
                        {
                            segStart = segEnd;
                            segEnd += arcLength;

                            if (position_px >= segStart && position_px < segEnd)
                            {
                                // 左下弯道
                                float segPos = position_px - segStart;
                                float angle = segPos / radius_px * 90.0f; // 角度（0-90）
                                angle = (90.0f + angle) * M_PI / 180.0f;  // 转换为弧度，从底部开始

                                x = -straightLength_px / 2.0f + radius_px * cos(angle);
                                y = straightLength_px / 2.0f + radius_px * sin(angle);
                            }
                            else
                            {
                                segStart = segEnd;
                                segEnd += leftStraight;

                                if (position_px >= segStart && position_px < segEnd)
                                {
                                    // 左直道
                                    float segPos = position_px - segStart;
                                    x = -straightLength_px / 2.0f - radius_px;
                                    y = straightLength_px / 2.0f + radius_px - segPos;
                                }
                                else
                                {
                                    segStart = segEnd;
                                    segEnd += arcLength;

                                    if (position_px >= segStart && position_px < segEnd)
                                    {
                                        // 左上弯道
                                        float segPos = position_px - segStart;
                                        float angle = segPos / radius_px * 90.0f; // 角度（0-90）
                                        angle = (180.0f + angle) * M_PI / 180.0f; // 转换为弧度，从左侧开始

                                        x = -straightLength_px / 2.0f + radius_px * cos(angle);
                                        y = -straightLength_px / 2.0f + radius_px + radius_px * sin(angle);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }

        return sf::Vector2f(x, y);
    }

    void draw(sf::RenderTarget &target)
    {
        target.draw(m_trackInner);
        target.draw(m_trackOuter);
        target.draw(m_trackMarkers);
    }

    float getTotalTrackLength() const
    {
        return m_totalTrackLength;
    }
};

// 车辆渲染器
class TestVehicleRenderer
{
private:
    sf::Font m_font;
    float m_vehicleLength; // 车辆长度（像素）
    float m_vehicleWidth;  // 车辆宽度（像素）

    sf::Color m_colorEmpty{80, 130, 200}; // 空载状态颜色
    sf::Color m_colorLoaded{200, 90, 40}; // 载货状态颜色

public:
    TestVehicleRenderer()
        : m_vehicleLength(TestConfig::VEHICLE_LENGTH_MM * TestConfig::MM_TO_PIXEL),
          m_vehicleWidth(TestConfig::VEHICLE_WIDTH_MM * TestConfig::MM_TO_PIXEL)
    {
        // 加载字体
        if (!m_font.loadFromFile("GUI/resources/fonts/Arial.ttf"))
        {
            std::cerr << "警告：无法加载字体文件，车辆ID将不显示" << std::endl;
        }
    }

    void drawVehicle(sf::RenderTarget &target, const SimpleVehicle &vehicle, const sf::Vector2f &position)
    {
        // 车身
        sf::RectangleShape body;
        body.setSize(sf::Vector2f(m_vehicleLength, m_vehicleWidth));
        body.setOrigin(m_vehicleLength / 2.0f, m_vehicleWidth / 2.0f);
        body.setPosition(position);

        // 根据载货状态设置颜色
        if (vehicle.isLoaded)
        {
            body.setFillColor(m_colorLoaded);
        }
        else
        {
            body.setFillColor(m_colorEmpty);
        }

        // 绘制车身
        target.draw(body);

        // 显示车辆ID
        if (m_font.getInfo().family != "")
        {
            sf::Text idText;
            idText.setFont(m_font);
            idText.setString(std::to_string(vehicle.id));
            idText.setCharacterSize(12);
            idText.setFillColor(sf::Color::White);

            // 居中文本
            sf::FloatRect textBounds = idText.getLocalBounds();
            idText.setOrigin(textBounds.width / 2.0f, textBounds.height / 2.0f);
            idText.setPosition(position);

            // 绘制ID
            target.draw(idText);
        }
    }
};

// 测试应用程序
class TestApplication
{
private:
    sf::RenderWindow m_window;
    sf::View m_view;
    TestTrackRenderer m_trackRenderer;
    TestVehicleRenderer m_vehicleRenderer;
    sf::Font m_font;

    std::vector<SimpleVehicle> m_vehicles;

    float m_simulationSpeed;
    float m_elapsedTime;
    float m_zoom;
    sf::Vector2f m_viewCenter;
    bool m_isPaused;

public:
    TestApplication()
        : m_window(sf::VideoMode(1280, 720), "车辆轨道渲染测试", sf::Style::Default),
          m_simulationSpeed(1.0f),
          m_elapsedTime(0.0f),
          m_zoom(1.0f),
          m_viewCenter(0.0f, 0.0f),
          m_isPaused(false)
    {
        // 初始化视图
        m_view = m_window.getDefaultView();

        // 加载字体
        if (!m_font.loadFromFile("GUI/resources/fonts/Arial.ttf"))
        {
            std::cerr << "警告：无法加载字体文件" << std::endl;
        }

        // 创建测试车辆
        createTestVehicles();
    }

    void createTestVehicles()
    {
        // 创建5辆均匀分布在轨道上的车辆
        float trackLength = m_trackRenderer.getTotalTrackLength();
        int vehicleCount = 5;

        for (int i = 0; i < vehicleCount; ++i)
        {
            float position = i * (trackLength / vehicleCount);
            bool isLoaded = (i % 2 == 0); // 交替载货状态
            m_vehicles.emplace_back(i + 1, position, isLoaded);
        }
    }

    void run()
    {
        sf::Clock clock;

        while (m_window.isOpen())
        {
            handleEvents();

            if (!m_isPaused)
            {
                float deltaTime = clock.restart().asSeconds();
                update(deltaTime);
            }
            else
            {
                clock.restart();
            }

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
                handleKeyPress(event.key.code);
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

    void handleKeyPress(sf::Keyboard::Key key)
    {
        switch (key)
        {
        case sf::Keyboard::Space:
            m_isPaused = !m_isPaused;
            break;
        case sf::Keyboard::R:
            // 重置视图
            m_viewCenter = sf::Vector2f(0.0f, 0.0f);
            m_zoom = 1.0f;
            m_view = m_window.getDefaultView();
            break;
        case sf::Keyboard::Num1:
            m_simulationSpeed = 0.5f;
            break;
        case sf::Keyboard::Num2:
            m_simulationSpeed = 1.0f;
            break;
        case sf::Keyboard::Num3:
            m_simulationSpeed = 2.0f;
            break;
        case sf::Keyboard::Num4:
            m_simulationSpeed = 5.0f;
            break;
        case sf::Keyboard::Num5:
            m_simulationSpeed = 10.0f;
            break;
        default:
            break;
        }
    }

    void update(float deltaTime)
    {
        // 更新车辆位置
        float speedMmPerSecond = 5000.0f * m_simulationSpeed; // 基础速度：5米/秒
        float distanceMm = speedMmPerSecond * deltaTime;

        for (auto &vehicle : m_vehicles)
        {
            vehicle.trackPosition += distanceMm;
            // 确保位置在轨道范围内
            if (vehicle.trackPosition >= m_trackRenderer.getTotalTrackLength())
            {
                vehicle.trackPosition -= m_trackRenderer.getTotalTrackLength();
            }
        }

        m_elapsedTime += deltaTime;
    }

    void render()
    {
        m_window.clear(sf::Color(40, 40, 40));

        // 应用当前视图
        m_window.setView(m_view);

        // 绘制轨道
        m_trackRenderer.draw(m_window);

        // 绘制车辆
        for (const auto &vehicle : m_vehicles)
        {
            sf::Vector2f position = m_trackRenderer.calculatePositionOnTrack(vehicle.trackPosition);
            m_vehicleRenderer.drawVehicle(m_window, vehicle, position);
        }

        // 切换回默认视图以绘制UI
        m_window.setView(m_window.getDefaultView());

        // 绘制信息文本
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

        std::string info = "轨道尺寸: 直道 " + std::to_string(static_cast<int>(TestConfig::TRACK_STRAIGHT_LENGTH_MM)) +
                           "mm, 弯道半径 " + std::to_string(static_cast<int>(TestConfig::TRACK_CURVE_RADIUS_MM)) + "mm\n" +
                           "轨道宽度: " + std::to_string(static_cast<int>(TestConfig::TRACK_WIDTH_MM)) + "mm\n" +
                           "车辆尺寸: " + std::to_string(static_cast<int>(TestConfig::VEHICLE_LENGTH_MM)) + "mm x " +
                           std::to_string(static_cast<int>(TestConfig::VEHICLE_WIDTH_MM)) + "mm\n" +
                           "模拟速度: " + std::to_string(m_simulationSpeed) + "x\n" +
                           "缩放级别: " + std::to_string(m_zoom) + "x\n" +
                           "空格键: 暂停/继续  R键: 重置视图  数字键1-5: 调整速度";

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