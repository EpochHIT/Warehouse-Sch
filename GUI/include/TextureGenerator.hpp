#ifndef TEXTURE_GENERATOR_HPP
#define TEXTURE_GENERATOR_HPP

#include <SFML/Graphics/Image.hpp>
#include <string>

/**
 * @brief 纹理生成器类
 * 用于生成基本的纹理
 */
class TextureGenerator
{
public:
    /**
     * @brief 生成轨道纹理
     * @param width 纹理宽度
     * @param height 纹理高度
     * @return 生成的纹理图像
     */
    static sf::Image generateTrackTexture(int width = 256, int height = 256);

    /**
     * @brief 生成输入站纹理
     * @param width 纹理宽度
     * @param height 纹理高度
     * @return 生成的纹理图像
     */
    static sf::Image generateInputStationTexture(int width = 256, int height = 256);

    /**
     * @brief 生成输出站纹理
     * @param width 纹理宽度
     * @param height 纹理高度
     * @return 生成的纹理图像
     */
    static sf::Image generateOutputStationTexture(int width = 256, int height = 256);

    /**
     * @brief 生成仓库纹理
     * @param width 纹理宽度
     * @param height 纹理高度
     * @return 生成的纹理图像
     */
    static sf::Image generateWarehouseTexture(int width = 256, int height = 256);

    /**
     * @brief 生成车辆纹理
     * @param width 纹理宽度
     * @param height 纹理高度
     * @return 生成的纹理图像
     */
    static sf::Image generateVehicleTexture(int width = 256, int height = 256);

private:
    /**
     * @brief 创建棋盘格纹理
     * @param image 目标图像
     * @param color1 第一种颜色
     * @param color2 第二种颜色
     * @param tileSize 格子大小
     */
    static void createCheckerboard(sf::Image &image, const sf::Color &color1, const sf::Color &color2, int tileSize);

    /**
     * @brief 创建渐变纹理
     * @param image 目标图像
     * @param startColor 起始颜色
     * @param endColor 结束颜色
     * @param horizontal 是否水平渐变
     */
    static void createGradient(sf::Image &image, const sf::Color &startColor, const sf::Color &endColor, bool horizontal = true);
};

#endif // TEXTURE_GENERATOR_HPP