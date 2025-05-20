#pragma once

// 车辆运动状态枚举
enum class VehicleMotionState
{
    IDLE,     // 空闲
    MOVING,   // 移动中
    LOADING,  // 装载中
    UNLOADING // 卸载中
};

// 车辆状态信息结构
struct VehicleState
{
    int id;                         // 车辆ID
    float position;                 // 当前位置（毫米）
    float speed;                    // 当前速度（毫米/秒）
    VehicleMotionState motionState; // 运动状态
    int currentLoad;                // 当前负载
    int capacity;                   // 最大容量
    int targetDeviceId;             // 目标设备ID（-1表示无目标）

    // 构造函数，设置默认值
    VehicleState() : id(0), position(0.0f), speed(0.0f),
                     motionState(VehicleMotionState::IDLE),
                     currentLoad(0), capacity(1),
                     targetDeviceId(-1) {}
};