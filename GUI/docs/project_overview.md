# 仓储穿梭车仿真系统项目概述

## 1. 项目简介

本项目是一个基于 C++和 SFML 开发的仓储穿梭车仿真系统，用于模拟和可视化仓储物流系统中的穿梭车运行状态。系统采用 3D 渲染技术，提供直观的可视化界面，支持实时监控和交互控制。

## 2. 系统架构

### 2.1 核心组件

#### MainWindow（主窗口）

- 负责整个 GUI 系统的窗口管理
- 处理系统级事件（窗口大小改变、关闭等）
- 协调子组件（仿真视图、状态面板、工具栏）
- 管理全局资源（字体、颜色等）

#### SimulationView（仿真视图）

- 管理和渲染仿真场景
- 实现视图变换（平移、缩放）
- 处理场景交互事件
- 支持 2D/3D 渲染切换

#### SimulationInterface（仿真接口）

- 定义前后端通信标准
- 管理仿真状态
- 处理车辆和设备状态更新
- 提供回调机制

#### OpenGLRenderer（OpenGL 渲染器）

- 负责 3D 场景渲染
- 管理着色器程序
- 处理模型和纹理
- 实现渲染管线

### 2.2 数据模型

#### DeviceState（设备状态）

```cpp
struct DeviceState {
    int id;                   // 设备ID
    DeviceType type;          // 设备类型
    float trackPosition;      // 轨道位置
    DeviceStatus status;      // 设备状态
    int capacity;             // 最大容量
    int currentLoad;          // 当前负载
    int materialId;           // 当前物料ID
    float processingProgress; // 处理进度
    int queuedTaskCount;      // 排队任务数
};
```

#### VehicleState（车辆状态）

```cpp
struct VehicleState {
    int id;                    // 车辆ID
    float position;            // 当前位置
    float speed;               // 当前速度
    VehicleMotionState state;  // 运动状态
    int currentLoad;           // 当前负载
    int capacity;              // 最大容量
    int targetDeviceId;        // 目标设备ID
};
```

## 3. 功能特性

### 3.1 已完成功能

1. **基础窗口系统**

   - 窗口创建和管理
   - 事件处理系统
   - 布局管理

2. **3D 渲染系统**

   - OpenGL 渲染管线
   - 着色器管理
   - 模型加载和渲染
   - 纹理管理

3. **交互系统**

   - 视图平移和缩放
   - 对象选择
   - 状态面板交互
   - 工具栏控制

4. **状态管理**
   - 设备状态更新
   - 车辆状态更新
   - 仿真速度控制
   - 暂停/继续功能

### 3.2 待完成功能

1. **3D 交互系统**

   - 射线投射
   - 对象选择优化
   - 碰撞检测

2. **性能优化**

   - 渲染管线优化
   - 资源池实现
   - 帧率控制

3. **测试系统**
   - 单元测试
   - 性能测试
   - 自动化测试

## 4. 技术栈

### 4.1 核心库

- C++17
- SFML 2.5+
- OpenGL 3.3+
- GLM
- GLEW

### 4.2 构建工具

- CMake 3.15+
- MinGW-w64
- Ninja

## 5. 构建说明

### 5.1 环境要求

- MinGW-w64 (GCC 8.1+)
- CMake 3.15+
- Ninja
- SFML 2.5+

### 5.2 构建步骤

1. 安装依赖

```bash
# Windows (使用MSYS2)
pacman -S mingw-w64-x86_64-cmake
pacman -S mingw-w64-x86_64-ninja
pacman -S mingw-w64-x86_64-sfml
```

2. 构建项目

```bash
mkdir build
cd build
cmake -G Ninja ..
ninja
```

### 5.3 运行

```bash
./WarehouseSimulation
```

## 6. 开发规范

### 6.1 代码风格

- 使用 C++17 标准
- 遵循 Google C++ Style Guide
- 使用 clang-format 进行代码格式化

### 6.2 命名规范

- 类名：大驼峰命名法（PascalCase）
- 成员变量：m\_前缀，小驼峰命名法（camelCase）
- 函数名：小驼峰命名法（camelCase）
- 常量：全大写下划线分隔（UPPER_CASE）

### 6.3 注释规范

- 使用 Doxygen 风格的注释
- 类、函数必须有文档注释
- 复杂逻辑需要详细注释

## 7. 项目进度

### 7.1 当前进度

- [x] 基础框架搭建
- [x] 3D 渲染系统
- [x] 状态管理系统
- [x] 基础交互系统
- [ ] 高级交互功能
- [ ] 性能优化
- [ ] 测试系统

### 7.2 下一步计划

1. 完善 3D 交互系统
2. 实现性能优化
3. 添加测试系统
4. 完善文档

## 8. 贡献指南

### 8.1 开发流程

1. Fork 项目
2. 创建特性分支
3. 提交更改
4. 发起 Pull Request

### 8.2 提交规范

- feat: 新功能
- fix: 修复 bug
- docs: 文档更新
- style: 代码格式
- refactor: 重构
- test: 测试
- chore: 构建过程或辅助工具的变动

## 9. 许可证

MIT License
