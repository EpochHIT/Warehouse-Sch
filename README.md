# 仓库模拟系统

这是一个基于 SFML 和 OpenGL 的仓库模拟系统，用于模拟和可视化仓库中的物流运作。

## 系统要求

- CMake 3.15 或更高版本
- Ninja 构建系统
- MinGW-w64（Windows）或 GCC（Linux）
- SFML 2.5
- OpenGL
- GLEW
- GLM

## 构建说明

### Windows

1. 安装必要的工具：

   - [CMake](https://cmake.org/download/)
   - [Ninja](https://ninja-build.org/)
   - [MinGW-w64](https://www.mingw-w64.org/)

2. 运行构建脚本：
   ```bash
   build.bat
   ```

### Linux

1. 安装必要的工具：

   ```bash
   sudo apt-get update
   sudo apt-get install cmake ninja-build g++ libsfml-dev libglew-dev libglm-dev
   ```

2. 运行构建脚本：
   ```bash
   chmod +x build.sh
   ./build.sh
   ```

## 运行

构建完成后，可执行文件将位于`build/bin`目录下：

- Windows: `build/bin/WarehouseSimulation.exe`
- Linux: `build/bin/WarehouseSimulation`

## 项目结构

```
.
├── GUI/                # GUI相关代码
│   ├── include/       # 头文件
│   └── src/          # 源文件
├── Simulation/        # 模拟引擎
│   ├── include/      # 头文件
│   └── src/         # 源文件
├── docs/             # 文档
├── resources/        # 资源文件
├── tests/           # 测试代码
├── CMakeLists.txt   # CMake配置文件
├── build.sh         # Linux构建脚本
└── build.bat        # Windows构建脚本
```

## 功能特性

- 3D 可视化界面
- 实时模拟仓库运作
- 设备状态监控
- 车辆路径规划
- 任务调度系统

## 开发进度

- [x] 基础 GUI 框架
- [x] 3D 渲染系统
- [x] 设备状态管理
- [x] 车辆控制系统
- [ ] 任务调度系统
- [ ] 性能优化
- [ ] 用户界面改进

## 贡献指南

1. Fork 本仓库
2. 创建特性分支
3. 提交更改
4. 推送到分支
5. 创建 Pull Request

## 许可证

本项目采用 MIT 许可证。详见[LICENSE](LICENSE)文件。
