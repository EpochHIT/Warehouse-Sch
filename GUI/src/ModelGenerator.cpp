#include "ModelGenerator.hpp"
#include <cmath>
#include <string>

static const std::string TRACK_TEXTURE = "resources/textures/track.png";
static const std::string INPUT_STATION_TEXTURE = "resources/textures/input_station.png";
static const std::string OUTPUT_STATION_TEXTURE = "resources/textures/output_station.png";
static const std::string WAREHOUSE_TEXTURE = "resources/textures/warehouse.png";
static const std::string VEHICLE_TEXTURE = "resources/textures/vehicle.png";

Model ModelGenerator::generateTrack(float length, float width, float height)
{
    // 创建轨道模型（由多个立方体组成）
    Model track;

    // 生成直线轨道段
    float segmentLength = 1000.0f; // 每段1米
    int segments = static_cast<int>(length / segmentLength);

    for (int i = 0; i < segments; ++i)
    {
        // 计算当前段的位置
        float x = i * segmentLength;

        // 生成轨道段
        Model segment = generateCube(segmentLength, height, width, TRACK_TEXTURE);

        // 设置位置
        glm::mat4 transform = glm::translate(glm::mat4(1.0f), glm::vec3(x, 0.0f, 0.0f));

        // 将段添加到轨道
        // TODO: 实现模型合并
        track.merge(segment, transform);
    }

    return track;
}

Model ModelGenerator::generateInputStation(float width, float height, float depth)
{
    Model station;

    // 主体结构
    Model mainBody = generateCube(width, height, depth, INPUT_STATION_TEXTURE);

    // 添加输入口
    float inputWidth = width * 0.3f;
    float inputHeight = height * 0.4f;
    float inputDepth = depth * 0.2f;
    Model input = generateCube(inputWidth, inputHeight, inputDepth, INPUT_STATION_TEXTURE);

    // 添加支撑柱
    float pillarRadius = width * 0.05f;
    float pillarHeight = height * 0.2f;
    Model pillar1 = generateCylinder(pillarRadius, pillarHeight, 8, INPUT_STATION_TEXTURE);
    Model pillar2 = generateCylinder(pillarRadius, pillarHeight, 8, INPUT_STATION_TEXTURE);

    // TODO: 合并所有部分
    station.merge(mainBody);
    station.merge(input, glm::translate(glm::mat4(1.0f), glm::vec3(0, height / 2 + inputHeight / 2, 0)));
    station.merge(pillar1, glm::translate(glm::mat4(1.0f), glm::vec3(-width / 3, -height / 2, depth / 3)));
    station.merge(pillar2, glm::translate(glm::mat4(1.0f), glm::vec3(width / 3, -height / 2, -depth / 3)));

    return station;
}

Model ModelGenerator::generateOutputStation(float width, float height, float depth)
{
    Model station;

    // 主体结构
    Model mainBody = generateCube(width, height, depth, OUTPUT_STATION_TEXTURE);

    // 添加输出口
    float outputWidth = width * 0.3f;
    float outputHeight = height * 0.4f;
    float outputDepth = depth * 0.2f;
    Model output = generateCube(outputWidth, outputHeight, outputDepth, OUTPUT_STATION_TEXTURE);

    // 添加支撑柱
    float pillarRadius = width * 0.05f;
    float pillarHeight = height * 0.2f;
    Model pillar1 = generateCylinder(pillarRadius, pillarHeight, 8, OUTPUT_STATION_TEXTURE);
    Model pillar2 = generateCylinder(pillarRadius, pillarHeight, 8, OUTPUT_STATION_TEXTURE);

    // TODO: 合并所有部分
    station.merge(mainBody);
    station.merge(output, glm::translate(glm::mat4(1.0f), glm::vec3(0, height / 2 + outputHeight / 2, 0)));
    station.merge(pillar1, glm::translate(glm::mat4(1.0f), glm::vec3(-width / 3, -height / 2, depth / 3)));
    station.merge(pillar2, glm::translate(glm::mat4(1.0f), glm::vec3(width / 3, -height / 2, -depth / 3)));

    return station;
}

Model ModelGenerator::generateWarehouse(float width, float height, float depth)
{
    Model warehouse;

    // 主体结构
    Model mainBody = generateCube(width, height, depth, WAREHOUSE_TEXTURE);

    // 添加屋顶
    float roofHeight = height * 0.2f;
    Model roof = generateCube(width * 1.1f, roofHeight, depth * 1.1f, WAREHOUSE_TEXTURE);

    // 添加支撑柱
    float pillarRadius = width * 0.05f;
    float pillarHeight = height * 0.8f;
    Model pillar1 = generateCylinder(pillarRadius, pillarHeight, 8, WAREHOUSE_TEXTURE);
    Model pillar2 = generateCylinder(pillarRadius, pillarHeight, 8, WAREHOUSE_TEXTURE);
    Model pillar3 = generateCylinder(pillarRadius, pillarHeight, 8, WAREHOUSE_TEXTURE);
    Model pillar4 = generateCylinder(pillarRadius, pillarHeight, 8, WAREHOUSE_TEXTURE);

    // TODO: 合并所有部分
    warehouse.merge(mainBody);
    warehouse.merge(roof, glm::translate(glm::mat4(1.0f), glm::vec3(0, height / 2 + roofHeight / 2, 0)));
    warehouse.merge(pillar1, glm::translate(glm::mat4(1.0f), glm::vec3(-width / 2, -height / 2, -depth / 2)));
    warehouse.merge(pillar2, glm::translate(glm::mat4(1.0f), glm::vec3(width / 2, -height / 2, -depth / 2)));
    warehouse.merge(pillar3, glm::translate(glm::mat4(1.0f), glm::vec3(-width / 2, -height / 2, depth / 2)));
    warehouse.merge(pillar4, glm::translate(glm::mat4(1.0f), glm::vec3(width / 2, -height / 2, depth / 2)));

    return warehouse;
}

Model ModelGenerator::generateVehicle(float length, float width, float height)
{
    Model vehicle;

    // 车身
    Model body = generateCube(length, height * 0.4f, width, VEHICLE_TEXTURE);

    // 驾驶室
    Model cabin = generateCube(length * 0.3f, height * 0.6f, width, VEHICLE_TEXTURE);

    // 车轮
    float wheelRadius = height * 0.2f;
    float wheelWidth = width * 0.1f;
    Model wheel1 = generateCylinder(wheelRadius, wheelWidth, 16, VEHICLE_TEXTURE);
    Model wheel2 = generateCylinder(wheelRadius, wheelWidth, 16, VEHICLE_TEXTURE);
    Model wheel3 = generateCylinder(wheelRadius, wheelWidth, 16, VEHICLE_TEXTURE);
    Model wheel4 = generateCylinder(wheelRadius, wheelWidth, 16, VEHICLE_TEXTURE);

    // TODO: 合并所有部分
    vehicle.merge(body);
    vehicle.merge(cabin, glm::translate(glm::mat4(1.0f), glm::vec3(length * 0.35f, height * 0.3f, 0)));
    vehicle.merge(wheel1, glm::translate(glm::mat4(1.0f), glm::vec3(-length / 2, -height / 2, width / 2)));
    vehicle.merge(wheel2, glm::translate(glm::mat4(1.0f), glm::vec3(length / 2, -height / 2, width / 2)));
    vehicle.merge(wheel3, glm::translate(glm::mat4(1.0f), glm::vec3(-length / 2, -height / 2, -width / 2)));
    vehicle.merge(wheel4, glm::translate(glm::mat4(1.0f), glm::vec3(length / 2, -height / 2, -width / 2)));

    return vehicle;
}

Model ModelGenerator::generateCube(float width, float height, float depth, const std::string &texturePath)
{
    Model cube;

    // 顶点数据
    std::vector<Model::Vertex> vertices = {
        // 前面
        {{-width / 2, -height / 2, depth / 2}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f}},
        {{width / 2, -height / 2, depth / 2}, {0.0f, 0.0f, 1.0f}, {1.0f, 0.0f}},
        {{width / 2, height / 2, depth / 2}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f}},
        {{-width / 2, height / 2, depth / 2}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f}},

        // 后面
        {{-width / 2, -height / 2, -depth / 2}, {0.0f, 0.0f, -1.0f}, {1.0f, 0.0f}},
        {{-width / 2, height / 2, -depth / 2}, {0.0f, 0.0f, -1.0f}, {1.0f, 1.0f}},
        {{width / 2, height / 2, -depth / 2}, {0.0f, 0.0f, -1.0f}, {0.0f, 1.0f}},
        {{width / 2, -height / 2, -depth / 2}, {0.0f, 0.0f, -1.0f}, {0.0f, 0.0f}},

        // 上面
        {{-width / 2, height / 2, -depth / 2}, {0.0f, 1.0f, 0.0f}, {0.0f, 1.0f}},
        {{-width / 2, height / 2, depth / 2}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f}},
        {{width / 2, height / 2, depth / 2}, {0.0f, 1.0f, 0.0f}, {1.0f, 0.0f}},
        {{width / 2, height / 2, -depth / 2}, {0.0f, 1.0f, 0.0f}, {1.0f, 1.0f}},

        // 下面
        {{-width / 2, -height / 2, -depth / 2}, {0.0f, -1.0f, 0.0f}, {0.0f, 1.0f}},
        {{width / 2, -height / 2, -depth / 2}, {0.0f, -1.0f, 0.0f}, {1.0f, 1.0f}},
        {{width / 2, -height / 2, depth / 2}, {0.0f, -1.0f, 0.0f}, {1.0f, 0.0f}},
        {{-width / 2, -height / 2, depth / 2}, {0.0f, -1.0f, 0.0f}, {0.0f, 0.0f}},

        // 右面
        {{width / 2, -height / 2, -depth / 2}, {1.0f, 0.0f, 0.0f}, {1.0f, 0.0f}},
        {{width / 2, height / 2, -depth / 2}, {1.0f, 0.0f, 0.0f}, {1.0f, 1.0f}},
        {{width / 2, height / 2, depth / 2}, {1.0f, 0.0f, 0.0f}, {0.0f, 1.0f}},
        {{width / 2, -height / 2, depth / 2}, {1.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},

        // 左面
        {{-width / 2, -height / 2, -depth / 2}, {-1.0f, 0.0f, 0.0f}, {0.0f, 0.0f}},
        {{-width / 2, -height / 2, depth / 2}, {-1.0f, 0.0f, 0.0f}, {1.0f, 0.0f}},
        {{-width / 2, height / 2, depth / 2}, {-1.0f, 0.0f, 0.0f}, {1.0f, 1.0f}},
        {{-width / 2, height / 2, -depth / 2}, {-1.0f, 0.0f, 0.0f}, {0.0f, 1.0f}}};

    // 索引数据
    std::vector<unsigned int> indices = {
        0, 1, 2, 2, 3, 0,       // 前面
        4, 5, 6, 6, 7, 4,       // 后面
        8, 9, 10, 10, 11, 8,    // 上面
        12, 13, 14, 14, 15, 12, // 下面
        16, 17, 18, 18, 19, 16, // 右面
        20, 21, 22, 22, 23, 20  // 左面
    };

    // 创建网格
    Model::Mesh mesh = cube.createMesh(vertices, indices, texturePath);
    cube.m_meshes.push_back(mesh);

    return cube;
}

Model ModelGenerator::generateCylinder(float radius, float height, int segments, const std::string &texturePath)
{
    Model cylinder;

    std::vector<Model::Vertex> vertices;
    std::vector<unsigned int> indices;

    // 生成顶点
    for (int i = 0; i <= segments; ++i)
    {
        float angle = (2.0f * M_PI * i) / segments;
        float x = radius * cos(angle);
        float z = radius * sin(angle);

        // 上圆顶点
        vertices.push_back({{x, height / 2, z}, {0.0f, 1.0f, 0.0f}, {0.5f + 0.5f * cos(angle), 0.5f + 0.5f * sin(angle)}});

        // 下圆顶点
        vertices.push_back({{x, -height / 2, z}, {0.0f, -1.0f, 0.0f}, {0.5f + 0.5f * cos(angle), 0.5f + 0.5f * sin(angle)}});
    }

    // 生成索引
    for (int i = 0; i < segments; ++i)
    {
        int top1 = i * 2;
        int top2 = (i + 1) * 2;
        int bottom1 = i * 2 + 1;
        int bottom2 = (i + 1) * 2 + 1;

        // 上三角形
        indices.push_back(top1);
        indices.push_back(top2);
        indices.push_back(bottom1);

        // 下三角形
        indices.push_back(bottom1);
        indices.push_back(top2);
        indices.push_back(bottom2);
    }

    // 创建网格
    Model::Mesh mesh = cylinder.createMesh(vertices, indices, texturePath);
    cylinder.m_meshes.push_back(mesh);

    return cylinder;
}