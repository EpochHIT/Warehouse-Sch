#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>
#include "SimulationInterface.hpp"
#include "OpenGLRenderer.hpp"

/**
 * @brief 仿真场景视图类
 *
 * 负责管理和渲染整个仿真场景，包括轨道、设备和车辆
 * 实现视图变换控制（平移、缩放）和对象选择功能
 * 作为GUI系统中负责场景显示的核心组件与仿真引擎交互
 */
class SimulationView
{
public:
    SimulationView(sf::RenderWindow &window, std::shared_ptr<SimulationInterface> simInterface);
    ~SimulationView();

    bool initialize();
    void handleEvent(const sf::Event &event);
    void update(float deltaTime);
    void render();

    /**
     * @brief 更新视图变换参数
     * @param deltaTime 帧时间
     */
    void updateViewTransforms(float deltaTime);

    /**
     * @brief 渲染世界场景
     * @param target SFML渲染目标
     */
    void renderWorld(sf::RenderTarget &target);

    /**
     * @brief 处理视图相关输入事件
     * @param event SFML事件对象
     * @param mousePos 鼠标当前位置（屏幕坐标）
     */
    void handleViewEvent(const sf::Event &event, const sf::Vector2f &mousePos);

    /**
     * @brief 更新视口
     * @param viewport 视口矩形
     */
    void updateViewport(const sf::FloatRect &viewport);

    /**
     * @brief 将屏幕坐标转换为世界坐标
     * @param screenPos 屏幕坐标
     * @return 世界坐标
     */
    sf::Vector2f screenToWorld(const sf::Vector2f &screenPos) const;

    /**
     * @brief 选择指定位置的对象
     * @param worldPos 世界坐标位置
     */
    void selectObjectAt(const sf::Vector2f &worldPos);

    /**
     * @brief 获取当前选中的对象
     * @return 选中对象指针（可能为nullptr）
     */
    std::shared_ptr<SimObject> getSelectedObject() const;

    /**
     * @brief 更新车辆状态
     * @param vehicles 车辆状态列表
     */
    void updateVehicleStates(const std::vector<VehicleState> &vehicles);

    /**
     * @brief 更新设备状态
     * @param devices 设备状态列表
     */
    void updateDeviceStates(const std::vector<DeviceState> &devices);

    /**
     * @brief 切换渲染模式
     * @param use3D 是否使用3D渲染
     */
    void toggle3DRendering();

    /**
     * @brief 设置视图中心
     * @param center 视图中心
     */
    void setViewCenter(const sf::Vector2f &center);

    /**
     * @brief 设置缩放级别
     * @param zoom 缩放级别
     */
    void setZoomLevel(float zoom);

private:
    sf::RenderWindow &m_window;
    std::shared_ptr<SimulationInterface> m_simInterface;
    std::unique_ptr<OpenGLRenderer> m_renderer;

    // 视图控制
    glm::vec3 m_viewCenter;
    float m_zoom;
    bool m_isDragging;
    sf::Vector2i m_lastMousePos;

    // 视图变换参数
    sf::View m_worldView;     // 世界坐标系视图
    sf::View m_uiView;        // UI叠加层视图
    float m_zoomLevel = 1.0f; // 当前缩放级别

    // 轨道参数
    float m_trackLength = 90000.0f; // 轨道总长度(mm)
    float m_curveRadius = 2500.0f;  // 弯道半径(mm)

    // 选择系统
    std::shared_ptr<SimObject> m_selectedObject; // 存储的状态数据
    std::vector<VehicleState> m_vehicles;        // 车辆状态
    std::vector<DeviceState> m_devices;          // 设备状态

    // 渲染模式
    bool m_use3DRendering = true; // 是否使用3D渲染

    /**
     * @brief 渲染UI层
     * @param target SFML渲染目标
     */
    void renderUI(sf::RenderTarget &target);

    void renderTrack(sf::RenderTarget &target);
    void renderWarehouses(sf::RenderTarget &target);
    void renderVehicles(sf::RenderTarget &target);

    // 辅助函数
    void handleMouseButton(const sf::Event::MouseButtonEvent &event);
    void handleMouseMove(const sf::Event::MouseMoveEvent &event);
    void handleMouseWheel(const sf::Event::MouseWheelEvent &event);
    void updateViewTransforms();
};