#ifndef RENDERER_HPP
#define RENDERER_HPP

#include <SFML/Graphics.hpp>
#include <memory>

/**
 * @brief 基础渲染器类
 * 定义所有渲染器的通用接口
 */
class Renderer
{
public:
    virtual ~Renderer() = default;

    /**
     * @brief 初始化渲染器
     * @param width 窗口宽度
     * @param height 窗口高度
     */
    virtual void initialize(unsigned int width, unsigned int height) = 0;

    /**
     * @brief 渲染场景
     * @param target SFML渲染目标
     */
    virtual void render(sf::RenderTarget &target) = 0;

    /**
     * @brief 更新视图变换
     * @param center 视图中心
     * @param zoom 缩放级别
     */
    virtual void updateView(const sf::Vector2f &center, float zoom) = 0;

    /**
     * @brief 更新视口
     * @param viewport 视口矩形
     */
    virtual void updateViewport(const sf::FloatRect &viewport) = 0;

protected:
    unsigned int m_width = 0;
    unsigned int m_height = 0;
};

#endif // RENDERER_HPP