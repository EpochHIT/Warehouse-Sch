# 仓库仿真系统开发记录

## 项目概述

本项目是一个基于 SFML 和 OpenGL 的 3D 仓库仿真系统，用于模拟和可视化仓库中的物流运输过程。

## 开发日志

### 2024-03-xx 项目初始化

1. 创建基本项目结构

   - GUI：用户界面和渲染相关代码
   - Core：核心业务逻辑
   - Physics：物理引擎相关代码
   - legacy：旧版本代码备份

2. 设置开发环境
   - 配置 SFML 2.6.2
   - 配置 OpenGL
   - 配置 GLM 数学库
   - 设置 CMake 构建系统

### 2024-03-xx 3D 渲染框架实现

1. 创建 OpenGL 渲染器

   - 实现`OpenGLRenderer`类
   - 设置着色器程序
   - 实现基本渲染管线
   - 添加光照系统

2. 集成到现有系统

   - 修改`SimulationView`以支持 3D 渲染
   - 实现 2D/3D 渲染模式切换
   - 添加相机控制系统

3. 待完成功能
   - [ ] 实现轨道 3D 渲染
   - [ ] 实现设备 3D 渲染
   - [ ] 实现车辆 3D 渲染
   - [ ] 实现网格系统
   - [ ] 添加阴影效果
   - [ ] 优化渲染性能

## 文件结构说明

### GUI 目录

- `OpenGLRenderer.hpp/cpp`：OpenGL 3D 渲染器
- `SimulationView.hpp/cpp`：仿真场景视图
- `TrackRenderer.hpp/cpp`：轨道渲染器
- `VehicleRenderer.hpp/cpp`：车辆渲染器
- `DeviceRenderer.hpp/cpp`：设备渲染器
- `WarehouseRenderer.hpp/cpp`：仓库渲染器
- `MainWindow.hpp/cpp`：主窗口
- `UIControls.hpp/cpp`：UI 控件
- `TaskList.hpp/cpp`：任务列表
- `StatusPanel.hpp/cpp`：状态面板
- `Toolbar.hpp/cpp`：工具栏

### Core 目录

- `SimObject.hpp`：仿真对象基类
- `DeviceState.hpp`：设备状态
- `SimulationInterface.hpp`：仿真接口
- `ConfigReader.hpp`：配置读取器

### Physics 目录

- 物理引擎相关代码

### legacy 目录

- 旧版本代码备份

## 构建说明

1. 依赖项

   - SFML 2.6.2
   - OpenGL
   - GLM
   - CMake 3.10+

2. 构建步骤
   ```bash
   mkdir build
   cd build
   cmake ..
   cmake --build .
   ```

## 下一步计划

1. 完成 3D 渲染功能
2. 优化渲染性能
3. 添加更多视觉效果
4. 完善物理引擎
5. 改进用户界面
