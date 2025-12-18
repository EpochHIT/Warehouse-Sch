# CLIO ROS集成示例代码

本目录包含用于CLIO系统的ROS集成示例代码，帮助你理解如何从RGBD和IMU数据获取TF信息。

## 文件说明

### 1. Launch文件

#### `clio_d435i.launch` - 完整的CLIO + RealSense D435i启动文件

启动RealSense相机和CLIO里程计系统，自动发布TF信息。

使用方法：
```bash
roslaunch clio_examples clio_d435i.launch
```

#### `clio_with_rviz.launch` - 带RViz可视化的完整系统

包含相机、CLIO和RViz可视化。

使用方法：
```bash
roslaunch clio_examples clio_with_rviz.launch
```

### 2. Python脚本

#### `tf_publisher_node.py` - TF发布节点

从CLIO的里程计输出发布TF变换。如果CLIO本身不发布TF，使用这个节点。

使用方法：
```bash
rosrun clio_examples tf_publisher_node.py
```

#### `tf_diagnostics.py` - TF诊断工具

检查TF系统状态，包括：
- TF树完整性
- 变换延迟
- 坐标系关系
- 数据频率

使用方法：
```bash
rosrun clio_examples tf_diagnostics.py
```

#### `sensor_synchronizer.py` - 传感器数据同步节点

确保RGBD图像和IMU数据时间同步。

使用方法：
```bash
rosrun clio_examples sensor_synchronizer.py
```

### 3. 配置文件

#### `clio_params.yaml` - CLIO参数配置

包含所有CLIO运行参数，包括：
- 特征检测参数
- IMU参数
- TF发布配置
- 相机-IMU外参

#### `camera_imu_calib.yaml` - 相机-IMU标定结果

Kalibr标定工具的输出格式，包含：
- 相机内参
- IMU噪声参数
- 相机-IMU外参

## 快速开始

### 步骤1：准备环境

```bash
# 创建ROS工作空间（如果还没有）
mkdir -p ~/catkin_ws/src
cd ~/catkin_ws/src

# 克隆示例代码（或复制这些文件）
mkdir clio_examples
cd clio_examples
# 将这些示例文件复制到这里

# 编译
cd ~/catkin_ws
catkin_make

# 设置环境
source devel/setup.bash
```

### 步骤2：连接硬件

1. 通过USB 3.0连接RealSense D435i
2. 验证连接：
```bash
rs-enumerate-devices
```

### 步骤3：启动系统

**选项A：最小化启动（测试用）**
```bash
# 终端1：启动相机
roslaunch realsense2_camera rs_camera.launch \
    enable_gyro:=true \
    enable_accel:=true \
    unite_imu_method:=linear_interpolation

# 终端2：启动CLIO
rosrun clio clio_node

# 终端3：发布TF（如果CLIO不自动发布）
rosrun clio_examples tf_publisher_node.py

# 终端4：可视化
rviz
```

**选项B：使用launch文件（推荐）**
```bash
roslaunch clio_examples clio_with_rviz.launch
```

### 步骤4：验证TF

```bash
# 检查TF树
rosrun tf view_frames
evince frames.pdf

# 监控TF
rosrun tf tf_monitor

# 查看特定变换
rosrun tf tf_echo odom base_link
```

## 常见问题

### Q1: 找不到TF变换

**症状**：
```
Exception: Lookup would require extrapolation into the past
```

**解决**：
```bash
# 检查时间同步
rosrun clio_examples tf_diagnostics.py

# 可能需要调整时间同步参数
rosparam set /clio_node/max_time_diff 0.1
```

### Q2: TF延迟过大

**症状**：
```
Most recent transform: 1.234 ( 0.500 sec old)
```

**解决**：
- 降低图像分辨率
- 减少特征点数量
- 检查CPU负载

### Q3: IMU数据不稳定

**解决**：
```bash
# 重新标定IMU
rosrun imu_utils imu_calib

# 更新标定参数
rosparam load camera_imu_calib.yaml
```

## 调试技巧

### 录制数据用于离线分析

```bash
# 录制所有传感器数据
rosbag record -O clio_debug.bag \
    /camera/color/image_raw \
    /camera/aligned_depth_to_color/image_raw \
    /camera/imu \
    /tf \
    /tf_static \
    /clio/odometry

# 回放
rosbag play clio_debug.bag --clock
```

### 实时监控

```bash
# 监控话题频率
rosrun rqt_topic rqt_topic

# 监控TF
rosrun rqt_tf_tree rqt_tf_tree

# 监控计算图
rqt_graph
```

### 性能分析

```bash
# 查看节点性能
rosrun rqt_top rqt_top

# 或使用命令行
top -p $(pgrep -f clio_node)
```

## 文件清单

```
clio_examples/
├── launch/
│   ├── clio_d435i.launch           # 基础启动文件
│   ├── clio_with_rviz.launch       # 带可视化的完整启动
│   └── clio_offline.launch         # 用于bag文件回放
├── scripts/
│   ├── tf_publisher_node.py        # TF发布节点
│   ├── tf_diagnostics.py           # TF诊断工具
│   └── sensor_synchronizer.py     # 传感器同步节点
├── config/
│   ├── clio_params.yaml            # CLIO参数
│   ├── camera_imu_calib.yaml       # 标定结果
│   └── rviz_config.rviz            # RViz配置
├── rviz/
│   └── clio.rviz                   # RViz配置文件
└── README.md                        # 本文件
```

## 进阶使用

### 自定义特征提取

编辑 `clio_params.yaml`:
```yaml
feature_detector:
  type: "ORB"  # 或 "SIFT", "SURF"
  max_features: 1000
  scale_factor: 1.2
  n_levels: 8
```

### 调整IMU融合权重

编辑 `clio_params.yaml`:
```yaml
imu_integration:
  gyro_noise: 0.01
  accel_noise: 0.1
  gyro_bias_noise: 0.001
  accel_bias_noise: 0.01
```

### 自定义坐标系

编辑launch文件中的静态TF：
```xml
<node pkg="tf" type="static_transform_publisher" name="camera_to_base"
    args="0.05 0 0.1 0 0 0 1 base_link camera_link 100"/>
```

参数格式：`x y z qx qy qz qw parent child period_ms`

## 相关资源

- [ROS TF教程](http://wiki.ros.org/tf2/Tutorials)
- [RealSense ROS包](https://github.com/IntelRealSense/realsense-ros)
- [Kalibr标定工具](https://github.com/ethz-asl/kalibr)
- [CLIO论文](链接到相关论文)

## 支持

如果遇到问题：
1. 查看 `CLIO_TF_Troubleshooting.md` 排查指南
2. 检查 `CLIO_RGBD_IMU_TF_Guide.md` 技术文档
3. 运行 `tf_diagnostics.py` 进行自动诊断
