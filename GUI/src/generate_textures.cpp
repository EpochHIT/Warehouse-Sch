#include <SFML/Graphics.hpp>
#include <iostream>
#include <filesystem>

int main()
{
    try
    {
        // 创建纹理目录
        std::filesystem::create_directories("textures");

        // 生成轨道纹理（灰色）
        sf::Image trackTexture;
        trackTexture.create(256, 256, sf::Color(150, 150, 150));
        trackTexture.saveToFile("textures/track.png");

        // 生成输入站纹理（蓝色）
        sf::Image inputStationTexture;
        inputStationTexture.create(256, 256, sf::Color(100, 150, 255));
        inputStationTexture.saveToFile("textures/input_station.png");

        // 生成输出站纹理（红色）
        sf::Image outputStationTexture;
        outputStationTexture.create(256, 256, sf::Color(255, 100, 100));
        outputStationTexture.saveToFile("textures/output_station.png");

        // 生成仓库纹理（灰色）
        sf::Image warehouseTexture;
        warehouseTexture.create(256, 256, sf::Color(180, 180, 180));
        warehouseTexture.saveToFile("textures/warehouse.png");

        // 生成车辆纹理（蓝色）
        sf::Image vehicleTexture;
        vehicleTexture.create(256, 256, sf::Color(50, 50, 150));
        vehicleTexture.saveToFile("textures/vehicle.png");

        std::cout << "Successfully generated all textures!" << std::endl;
        return 0;
    }
    catch (const std::exception &e)
    {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
}