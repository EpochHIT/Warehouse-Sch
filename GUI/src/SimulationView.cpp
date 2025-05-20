#include "SimulationView.hpp"
#include "MockSimulationInterface.hpp"
#include <iostream>
#include <cmath>
#include "DeviceState.hpp"
#include "OpenGLRenderer.hpp"
#include <glm/gtc/matrix_transform.hpp>

SimulationView::SimulationView(sf::RenderWindow &window, std::shared_ptr<SimulationInterface> simInterface)
    : m_window(window), m_simInterface(simInterface), m_viewCenter(0.0f, 0.0f, 0.0f), m_zoom(1.0f), m_isDragging(false)
{
}

SimulationView::~SimulationView()
{
}

/**
 * @brief 初始化仿真视图
 * @param font 字体引用
 * @param simInterface 仿真接口
 */
void SimulationView::initialize(sf::Font &font, std::shared_ptr<SimulationInterface> simInterface)
{
    m_simInterface = simInterface;

    m_viewCenter = glm::vec3(0.0f, 0.0f, 0.0f);
    m_zoom = 1.0f;

    m_renderer = std::make_unique<OpenGLRenderer>();
    if (!m_renderer->initialize())
    {
        return;
    }

    m_worldView.setSize(1280, 720);
    m_worldView.setCenter(m_viewCenter);

    m_uiView.setSize(1280, 720);
    m_uiView.setCenter(640, 360);

    m_trackLength = 90000.0f;
    m_curveRadius = 2500.0f;

    if (m_simInterface)
    {
        m_vehicles = m_simInterface->getVehicleStates();
        m_devices = m_simInterface->getDeviceStates();
    }

    m_viewCenter = glm::vec3(m_trackLength / 2, m_curveRadius * 2, 0.0f);
    updateViewTransforms();
}

/**
 * @brief 更新视图变换参数
 * @param deltaTime 帧时间
 */
void SimulationView::updateViewTransforms(float deltaTime)
{
    m_worldView.setCenter(m_viewCenter);
    m_worldView.setSize(sf::Vector2f(m_trackLength * 1.2f, m_curveRadius * 4) / m_zoom);

    if (m_renderer)
    {
        m_renderer->updateView(m_viewCenter, m_zoom);
    }
}

/**
 * @brief 渲染世界场景
 * @param target SFML渲染目标
 */
void SimulationView::renderWorld(sf::RenderTarget &target)
{
    if (m_use3DRendering && m_renderer)
    {
        m_renderer->render(target);
    }
    else
    {
        target.setView(m_worldView);
        renderTrack(target);
        renderWarehouses(target);
        renderVehicles(target);
    }

    target.setView(m_uiView);
    renderUI(target);
}

/**
 * @brief 渲染轨道
 * @param target SFML渲染目标
 */
void SimulationView::renderTrack(sf::RenderTarget &target)
{
    // 2D渲染逻辑已移除，统一使用OpenGLRenderer
}

/**
 * @brief 渲染仓库/接口设备
 * @param target SFML渲染目标
 */
void SimulationView::renderWarehouses(sf::RenderTarget &target)
{
    // 2D渲染逻辑已移除，统一使用OpenGLRenderer
}

/**
 * @brief 渲染车辆
 * @param target SFML渲染目标
 */
void SimulationView::renderVehicles(sf::RenderTarget &target)
{
    // 2D渲染逻辑已移除，统一使用OpenGLRenderer
}

/**
 * @brief 渲染UI层
 * @param target SFML渲染目标
 */
void SimulationView::renderUI(sf::RenderTarget &target)
{
    // 保留UI渲染逻辑
}

/**
 * @brief 处理视图相关输入事件
 * @param event SFML事件对象
 * @param mousePos 鼠标当前位置（屏幕坐标）
 */
void SimulationView::handleEvent(const sf::Event &event)
{
    switch (event.type)
    {
    case sf::Event::MouseButtonPressed:
    case sf::Event::MouseButtonReleased:
        handleMouseButton(event.mouseButton);
        break;
    case sf::Event::MouseMoved:
        handleMouseMove(event.mouseMove);
        break;
    case sf::Event::MouseWheelScrolled:
        handleMouseWheel(event.mouseWheelScroll);
        break;
    default:
        break;
    }
}

void SimulationView::handleMouseButton(const sf::Event::MouseButtonEvent &event)
{
    if (event.button == sf::Mouse::Left)
    {
        if (event.type == sf::Event::MouseButtonPressed)
        {
            m_isDragging = true;
            m_lastMousePos = sf::Vector2i(event.x, event.y);
        }
        else
        {
            m_isDragging = false;
        }
    }
}

void SimulationView::handleMouseMove(const sf::Event::MouseMoveEvent &event)
{
    if (m_isDragging)
    {
        sf::Vector2i currentPos(event.x, event.y);
        sf::Vector2i delta = currentPos - m_lastMousePos;

        // 更新视图中心
        m_viewCenter.x -= delta.x * 0.01f / m_zoom;
        m_viewCenter.y += delta.y * 0.01f / m_zoom;

        m_lastMousePos = currentPos;
    }
}

void SimulationView::handleMouseWheel(const sf::Event::MouseWheelEvent &event)
{
    // 更新缩放级别
    float zoomFactor = 1.0f + event.delta * 0.1f;
    m_zoom *= zoomFactor;

    // 限制缩放范围
    m_zoom = std::max(0.1f, std::min(m_zoom, 10.0f));
}

/**
 * @brief 更新视口
 * @param viewport 视口矩形
 */
void SimulationView::updateViewport(const sf::FloatRect &viewport)
{
    m_worldView.setViewport(viewport);
    m_uiView.setViewport(viewport);

    // 更新OpenGL视口
    if (m_renderer)
    {
        m_renderer->updateViewport(viewport);
    }
}

/**
 * @brief 将屏幕坐标转换为世界坐标
 * @param screenPos 屏幕坐标
 * @return 世界坐标
 */
sf::Vector2f SimulationView::screenToWorld(const sf::Vector2f &screenPos) const
{
    return m_worldView.getInverse().transformPoint(screenPos);
}

/**
 * @brief 选择指定位置的对象
 * @param worldPos 世界坐标位置
 */
void SimulationView::selectObjectAt(const sf::Vector2f &worldPos)
{
    // TODO: 实现3D对象选择
    // 1. 实现射线投射
    // 2. 检测与对象的碰撞
    // 3. 选择最近的对象
}

/**
 * @brief 获取当前选中的对象
 * @return 选中对象指针（可能为nullptr）
 */
std::shared_ptr<SimObject> SimulationView::getSelectedObject() const
{
    return m_selectedObject;
}

/**
 * @brief 更新车辆状态
 * @param vehicles 车辆状态列表
 */
void SimulationView::updateVehicles(const std::vector<VehicleState> &vehicles)
{
    m_vehicles = vehicles;
    if (m_renderer)
    {
        m_renderer->updateVehicles(vehicles);
    }
}

/**
 * @brief 更新设备状态
 * @param devices 设备状态列表
 */
void SimulationView::updateDevices(const std::vector<DeviceState> &devices)
{
    m_devices = devices;
    if (m_renderer)
    {
        m_renderer->updateDevices(devices);
    }
}

void SimulationView::setRenderMode(bool use3D)
{
    m_use3DRendering = use3D;
}