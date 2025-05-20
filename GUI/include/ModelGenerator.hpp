#ifndef MODEL_GENERATOR_HPP
#define MODEL_GENERATOR_HPP

#include "Model.hpp"
#include <glm/glm.hpp>
#include <vector>

/**
 * @brief 模型生成器类
 * 用于生成基本的3D模型
 */
class ModelGenerator
{
public:
    /**
     * @brief 生成轨道模型
     * @param length 轨道长度
     * @param width 轨道宽度
     * @param height 轨道高度
     * @return 轨道模型
     */
    static Model generateTrack(float length, float width, float height);

    /**
     * @brief 生成输入站模型
     * @param width 宽度
     * @param height 高度
     * @param depth 深度
     * @return 输入站模型
     */
    static Model generateInputStation(float width, float height, float depth);

    /**
     * @brief 生成输出站模型
     * @param width 宽度
     * @param height 高度
     * @param depth 深度
     * @return 输出站模型
     */
    static Model generateOutputStation(float width, float height, float depth);

    /**
     * @brief 生成仓库模型
     * @param width 宽度
     * @param height 高度
     * @param depth 深度
     * @return 仓库模型
     */
    static Model generateWarehouse(float width, float height, float depth);

    /**
     * @brief 生成车辆模型
     * @param length 长度
     * @param width 宽度
     * @param height 高度
     * @return 车辆模型
     */
    static Model generateVehicle(float length, float width, float height);

private:
    /**
     * @brief 生成立方体模型
     * @param width 宽度
     * @param height 高度
     * @param depth 深度
     * @return 立方体模型
     */
    static Model generateCube(float width, float height, float depth);

    /**
     * @brief 生成圆柱体模型
     * @param radius 半径
     * @param height 高度
     * @param segments 分段数
     * @return 圆柱体模型
     */
    static Model generateCylinder(float radius, float height, int segments);
};

#endif // MODEL_GENERATOR_HPP