#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <memory>
#include <vector>
#include <functional>

namespace WarehouseUI
{

    /**
     * @brief 对齐方式枚举
     */
    enum class Alignment
    {
        TopLeft,      ///< 左上对齐
        TopCenter,    ///< 顶部居中对齐
        TopRight,     ///< 右上对齐
        CenterLeft,   ///< 左侧居中对齐
        Center,       ///< 完全居中对齐
        CenterRight,  ///< 右侧居中对齐
        BottomLeft,   ///< 左下对齐
        BottomCenter, ///< 底部居中对齐
        BottomRight   ///< 右下对齐
    };

    /**
     * @brief 尺寸类型枚举
     */
    enum class SizeType
    {
        Fixed,   ///< 固定尺寸（像素）
        Percent, ///< 百分比尺寸（相对于父容器）
        Auto     ///< 自动尺寸（基于内容）
    };

    /**
     * @brief 尺寸定义结构体
     */
    struct SizeDefinition
    {
        float value;   ///< 尺寸数值
        SizeType type; ///< 尺寸类型

        /**
         * @brief 构造固定尺寸定义
         * @param pixels 像素值
         * @return 固定尺寸定义
         */
        static SizeDefinition Fixed(float pixels)
        {
            return {pixels, SizeType::Fixed};
        }

        /**
         * @brief 构造百分比尺寸定义
         * @param percent 百分比值(0-100)
         * @return 百分比尺寸定义
         */
        static SizeDefinition Percent(float percent)
        {
            return {percent, SizeType::Percent};
        }

        /**
         * @brief 构造自动尺寸定义
         * @return 自动尺寸定义
         */
        static SizeDefinition Auto()
        {
            return {0.f, SizeType::Auto};
        }

        /**
         * @brief 从字符串解析尺寸定义
         * @param str 字符串，格式为"数值px"或"数值%"
         * @return 尺寸定义
         */
        static SizeDefinition FromString(const std::string &str)
        {
            if (str == "auto")
            {
                return Auto();
            }

            size_t percentPos = str.find('%');
            if (percentPos != std::string::npos)
            {
                float percent = std::stof(str.substr(0, percentPos));
                return Percent(percent);
            }

            size_t pxPos = str.find("px");
            if (pxPos != std::string::npos)
            {
                float pixels = std::stof(str.substr(0, pxPos));
                return Fixed(pixels);
            }

            // 默认为像素
            return Fixed(std::stof(str));
        }
    };

    /**
     * @brief 计算给定尺寸定义相对于父容器的实际像素值
     *
     * @param def 尺寸定义
     * @param parentSize 父容器尺寸（像素）
     * @param contentSize 内容尺寸（用于Auto模式，像素）
     * @return 计算后的实际像素值
     */
    float ComputeActualSize(const SizeDefinition &def, float parentSize, float contentSize = 0.f)
    {
        switch (def.type)
        {
        case SizeType::Fixed:
            return def.value;
        case SizeType::Percent:
            return (def.value / 100.f) * parentSize;
        case SizeType::Auto:
            return contentSize;
        default:
            return 0.f;
        }
    }

    /**
     * @brief 边界盒类 - 提供类似HTML/CSS的布局功能
     *
     * 边界盒是UI组件的容器，可以嵌套使用，提供灵活的布局功能。
     * 支持固定尺寸、百分比尺寸和自动尺寸，以及9种对齐方式。
     */
    class BoundingBox
    {
    public:
        /**
         * @brief 构造函数
         *
         * @param position 位置（相对于父容器）
         * @param size 尺寸
         * @param alignment 对齐方式
         */
        BoundingBox(
            const sf::Vector2f &position = sf::Vector2f(0, 0),
            const sf::Vector2f &size = sf::Vector2f(100, 100),
            Alignment alignment = Alignment::TopLeft)
            : m_position(position), m_size(size), m_alignment(alignment), m_visible(true), m_parent(nullptr)
        {
        }

        /**
         * @brief 使用尺寸定义构造
         *
         * @param x X坐标定义
         * @param y Y坐标定义
         * @param width 宽度定义
         * @param height 高度定义
         * @param alignment 对齐方式
         */
        BoundingBox(
            const SizeDefinition &x,
            const SizeDefinition &y,
            const SizeDefinition &width,
            const SizeDefinition &height,
            Alignment alignment = Alignment::TopLeft)
            : m_positionDef{x, y}, m_sizeDef{width, height}, m_alignment(alignment), m_visible(true), m_parent(nullptr)
        {
            // 初始值，将在更新布局时重新计算
            m_position = sf::Vector2f(0, 0);
            m_size = sf::Vector2f(0, 0);
        }

        /**
         * @brief 析构函数
         */
        virtual ~BoundingBox() = default;

        /**
         * @brief 设置位置
         * @param position 新位置
         */
        void setPosition(const sf::Vector2f &position)
        {
            m_position = position;
            updateChildrenLayout();
        }

        /**
         * @brief 使用尺寸定义设置位置
         * @param x X坐标定义
         * @param y Y坐标定义
         */
        void setPosition(const SizeDefinition &x, const SizeDefinition &y)
        {
            m_positionDef[0] = x;
            m_positionDef[1] = y;

            if (m_parent)
            {
                updateLayout(m_parent->getGlobalBounds());
            }
        }

        /**
         * @brief 获取位置
         * @return 位置
         */
        const sf::Vector2f &getPosition() const
        {
            return m_position;
        }

        /**
         * @brief 设置尺寸
         * @param size 新尺寸
         */
        void setSize(const sf::Vector2f &size)
        {
            m_size = size;
            updateChildrenLayout();
        }

        /**
         * @brief 使用尺寸定义设置尺寸
         * @param width 宽度定义
         * @param height 高度定义
         */
        void setSize(const SizeDefinition &width, const SizeDefinition &height)
        {
            m_sizeDef[0] = width;
            m_sizeDef[1] = height;

            if (m_parent)
            {
                updateLayout(m_parent->getGlobalBounds());
            }
            else
            {
                // 无父容器时，假设为固定尺寸
                m_size.x = ComputeActualSize(width, 0);
                m_size.y = ComputeActualSize(height, 0);
                updateChildrenLayout();
            }
        }

        /**
         * @brief 获取尺寸
         * @return 尺寸
         */
        const sf::Vector2f &getSize() const
        {
            return m_size;
        }

        /**
         * @brief 设置对齐方式
         * @param alignment 新对齐方式
         */
        void setAlignment(Alignment alignment)
        {
            m_alignment = alignment;
            if (m_parent)
            {
                updateLayout(m_parent->getGlobalBounds());
            }
        }

        /**
         * @brief 获取对齐方式
         * @return 对齐方式
         */
        Alignment getAlignment() const
        {
            return m_alignment;
        }

        /**
         * @brief 设置可见性
         * @param visible 是否可见
         */
        void setVisible(bool visible)
        {
            m_visible = visible;
        }

        /**
         * @brief 是否可见
         * @return 可见性
         */
        bool isVisible() const
        {
            return m_visible;
        }

        /**
         * @brief 获取局部边界
         * @return 局部边界矩形
         */
        sf::FloatRect getLocalBounds() const
        {
            return sf::FloatRect(0, 0, m_size.x, m_size.y);
        }

        /**
         * @brief 获取全局边界
         * @return 全局边界矩形
         */
        sf::FloatRect getGlobalBounds() const
        {
            return sf::FloatRect(m_position.x, m_position.y, m_size.x, m_size.y);
        }

        /**
         * @brief 检查点是否在边界盒内
         * @param point 全局坐标点
         * @return 是否在边界内
         */
        bool contains(const sf::Vector2f &point) const
        {
            return getGlobalBounds().contains(point);
        }

        /**
         * @brief 添加子边界盒
         * @param child 子边界盒
         */
        void addChild(std::shared_ptr<BoundingBox> child)
        {
            if (child)
            {
                child->m_parent = this;
                m_children.push_back(child);
                child->updateLayout(getGlobalBounds());
            }
        }

        /**
         * @brief 移除子边界盒
         * @param child 要移除的子边界盒
         * @return 是否成功移除
         */
        bool removeChild(const std::shared_ptr<BoundingBox> &child)
        {
            auto it = std::find(m_children.begin(), m_children.end(), child);
            if (it != m_children.end())
            {
                (*it)->m_parent = nullptr;
                m_children.erase(it);
                return true;
            }
            return false;
        }

        /**
         * @brief 清除所有子边界盒
         */
        void clearChildren()
        {
            for (auto &child : m_children)
            {
                child->m_parent = nullptr;
            }
            m_children.clear();
        }

        /**
         * @brief 获取子边界盒列表
         * @return 子边界盒列表
         */
        const std::vector<std::shared_ptr<BoundingBox>> &getChildren() const
        {
            return m_children;
        }

        /**
         * @brief 设置点击回调
         * @param callback 点击回调函数
         */
        void setClickCallback(std::function<void()> callback)
        {
            m_clickCallback = std::move(callback);
        }

        /**
         * @brief 处理点击事件
         * @param point 点击位置（全局坐标）
         * @return 是否处理了点击
         */
        bool handleClick(const sf::Vector2f &point)
        {
            if (!m_visible)
            {
                return false;
            }

            // 先检查子元素是否处理了点击
            for (auto it = m_children.rbegin(); it != m_children.rend(); ++it)
            {
                if ((*it)->handleClick(point))
                {
                    return true;
                }
            }

            // 再检查自身是否可以处理点击
            if (contains(point) && m_clickCallback)
            {
                m_clickCallback();
                return true;
            }

            return false;
        }

        /**
         * @brief 更新边界盒的布局
         * @param parentBounds 父容器的边界
         */
        void updateLayout(const sf::FloatRect &parentBounds)
        {
            // 计算实际尺寸
            if (m_sizeDef[0].type != SizeType::Fixed || m_sizeDef[1].type != SizeType::Fixed)
            {
                m_size.x = ComputeActualSize(m_sizeDef[0], parentBounds.width);
                m_size.y = ComputeActualSize(m_sizeDef[1], parentBounds.height);
            }

            // 计算实际位置
            float x = parentBounds.left;
            float y = parentBounds.top;

            if (m_positionDef[0].type != SizeType::Fixed)
            {
                x += ComputeActualSize(m_positionDef[0], parentBounds.width);
            }
            else
            {
                x += m_positionDef[0].value;
            }

            if (m_positionDef[1].type != SizeType::Fixed)
            {
                y += ComputeActualSize(m_positionDef[1], parentBounds.height);
            }
            else
            {
                y += m_positionDef[1].value;
            }

            // 应用对齐方式
            switch (m_alignment)
            {
            case Alignment::TopCenter:
                x = parentBounds.left + (parentBounds.width - m_size.x) / 2.0f;
                break;
            case Alignment::TopRight:
                x = parentBounds.left + parentBounds.width - m_size.x;
                break;
            case Alignment::CenterLeft:
                y = parentBounds.top + (parentBounds.height - m_size.y) / 2.0f;
                break;
            case Alignment::Center:
                x = parentBounds.left + (parentBounds.width - m_size.x) / 2.0f;
                y = parentBounds.top + (parentBounds.height - m_size.y) / 2.0f;
                break;
            case Alignment::CenterRight:
                x = parentBounds.left + parentBounds.width - m_size.x;
                y = parentBounds.top + (parentBounds.height - m_size.y) / 2.0f;
                break;
            case Alignment::BottomLeft:
                y = parentBounds.top + parentBounds.height - m_size.y;
                break;
            case Alignment::BottomCenter:
                x = parentBounds.left + (parentBounds.width - m_size.x) / 2.0f;
                y = parentBounds.top + parentBounds.height - m_size.y;
                break;
            case Alignment::BottomRight:
                x = parentBounds.left + parentBounds.width - m_size.x;
                y = parentBounds.top + parentBounds.height - m_size.y;
                break;
            default: // TopLeft或默认情况
                break;
            }

            m_position = sf::Vector2f(x, y);

            // 更新子元素布局
            updateChildrenLayout();
        }

        /**
         * @brief 绘制边界盒及其子元素（调试用）
         * @param target 渲染目标
         * @param debugMode 是否显示边界
         * @param color 边界颜色
         */
        void draw(sf::RenderTarget &target, bool debugMode = false, sf::Color color = sf::Color(255, 0, 0, 128)) const
        {
            if (!m_visible)
            {
                return;
            }

            // 在调试模式下绘制边界
            if (debugMode)
            {
                sf::RectangleShape shape(m_size);
                shape.setPosition(m_position);
                shape.setFillColor(sf::Color::Transparent);
                shape.setOutlineColor(color);
                shape.setOutlineThickness(1.0f);
                target.draw(shape);
            }

            // 绘制子元素
            for (const auto &child : m_children)
            {
                child->draw(target, debugMode);
            }
        }

    protected:
        /**
         * @brief 更新所有子元素的布局
         */
        void updateChildrenLayout()
        {
            sf::FloatRect bounds = getGlobalBounds();
            for (auto &child : m_children)
            {
                child->updateLayout(bounds);
            }
        }

    protected:
        sf::Vector2f m_position;                              ///< 当前位置（像素）
        sf::Vector2f m_size;                                  ///< 当前尺寸（像素）
        std::array<SizeDefinition, 2> m_positionDef;          ///< 位置定义 [x, y]
        std::array<SizeDefinition, 2> m_sizeDef;              ///< 尺寸定义 [width, height]
        Alignment m_alignment;                                ///< 对齐方式
        bool m_visible;                                       ///< 可见性
        BoundingBox *m_parent;                                ///< 父容器
        std::vector<std::shared_ptr<BoundingBox>> m_children; ///< 子元素列表
        std::function<void()> m_clickCallback;                ///< 点击回调
    };

} // namespace WarehouseUI