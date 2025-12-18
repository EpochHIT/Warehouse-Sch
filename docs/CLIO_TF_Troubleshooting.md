# CLIO TF问题排查指南

## 快速诊断流程

当你遇到"有了输入源但是获得TF信息这一块有问题"时，按照以下流程排查：

## 第一步：确认数据源正常

### 1.1 检查相机数据

```bash
# 列出所有话题
rostopic list

# 应该看到类似这些话题：
# /camera/color/image_raw
# /camera/aligned_depth_to_color/image_raw
# /camera/color/camera_info
# /camera/imu

# 检查图像话题频率
rostopic hz /camera/color/image_raw
# 预期: 30Hz左右

rostopic hz /camera/aligned_depth_to_color/image_raw
# 预期: 30Hz左右

# 查看图像
rosrun image_view image_view image:=/camera/color/image_raw
rosrun image_view image_view image:=/camera/aligned_depth_to_color/image_raw
```

### 1.2 检查IMU数据

```bash
# 检查IMU话题频率
rostopic hz /camera/imu
# 预期: 200Hz左右（D435i内置IMU）

# 查看IMU原始数据
rostopic echo /camera/imu -n 5

# 检查IMU数据是否合理
rostopic echo /camera/imu | grep -A3 "angular_velocity"
rostopic echo /camera/imu | grep -A3 "linear_acceleration"
```

**如果这一步有问题**：
- 相机驱动没有正常启动
- USB连接问题（需要USB 3.0）
- 检查 `realsense-viewer` 能否正常显示数据

## 第二步：检查CLIO节点状态

### 2.1 确认CLIO节点运行

```bash
# 查看运行的节点
rosnode list

# 应该看到CLIO相关节点，例如：
# /clio_node
# /clio_odometry
# 或类似名称

# 查看节点信息
rosnode info /clio_node

# 检查节点订阅的话题
rosnode info /clio_node | grep -A10 "Subscriptions"

# 检查节点发布的话题
rosnode info /clio_node | grep -A10 "Publications"
```

### 2.2 查看CLIO日志

```bash
# 查看节点输出
rosnode info /clio_node

# 如果节点有问题，查看日志
roscd clio
cat ~/.ros/log/latest/clio_node-*.log

# 实时查看日志
tail -f ~/.ros/log/latest/clio_node-*.log
```

**常见错误信息**：
```
Error: No depth information available
→ 深度图像没有对齐或质量差

Error: IMU data timeout
→ IMU数据频率不够或丢失

Error: Feature tracking lost
→ 特征点跟踪失败，可能是光照或运动过快

Error: Cannot find transformation between frames
→ TF树不完整，外参配置错误
```

## 第三步：检查TF发布

### 3.1 查看TF话题

```bash
# 查看tf话题
rostopic list | grep tf

# 应该看到：
# /tf
# /tf_static

# 检查tf发布频率
rostopic hz /tf
# 预期: 30-200Hz，取决于CLIO配置

rostopic hz /tf_static
# 预期: 应该有输出（虽然频率很低）

# 查看tf内容
rostopic echo /tf -n 1
rostopic echo /tf_static
```

### 3.2 检查TF树结构

```bash
# 生成TF树图
rosrun tf view_frames

# 会生成frames.pdf文件，查看：
evince frames.pdf
# 或
xdg-open frames.pdf

# 使用TF监控工具
rosrun tf tf_monitor

# 预期输出示例：
# Frame: odom Parent: map (Broadcaster: /clio_node)
# Average rate: 30.000 Hz
# Most recent transform: 1.234 ( 0.003 sec old)
```

**正常的TF树应该是**：
```
map → odom → base_link → camera_link
                      └→ imu_link
```

**如果TF树不完整**：
- 检查是否缺少静态TF发布
- 检查CLIO是否配置为发布TF

### 3.3 测试特定TF变换

```bash
# 查看两个坐标系之间的变换
rosrun tf tf_echo odom base_link

# 预期输出：
# At time 1234.567
# - Translation: [0.123, 0.456, 0.789]
# - Rotation: in Quaternion [0.000, 0.000, 0.000, 1.000]
#             in RPY (radian) [0.000, 0.000, 0.000]
#             in RPY (degree) [0.000, 0.000, 0.000]

# 如果看到错误：
# Exception: Lookup would require extrapolation into the past
# → TF时间戳有问题

# Exception: Frame does not exist
# → 坐标系名称错误或TF未发布
```

## 第四步：诊断具体问题

### 问题A: TF完全没有发布

**症状**：
```bash
rostopic echo /tf
# 没有任何输出
```

**原因排查**：
1. CLIO节点没有配置为发布TF
2. 节点崩溃或启动失败

**解决方案**：
```bash
# 1. 检查launch文件配置
cat your_clio.launch | grep publish_tf

# 应该有：
# <param name="publish_tf" value="true"/>

# 2. 如果CLIO不直接发布TF，需要单独的TF发布节点
# 检查是否有odometry to TF的转换节点
rosrun robot_localization odometry_to_tf

# 或使用自定义脚本（见CLIO_RGBD_IMU_TF_Guide.md中的CLIOTFPublisher）
```

### 问题B: TF频率太低或有大延迟

**症状**：
```bash
rosrun tf tf_monitor
# Most recent transform: 5.234 ( 5.003 sec old)  ← 延迟太大
```

**原因排查**：
```bash
# 1. 检查CLIO节点CPU使用率
top -p $(pgrep -f clio)

# 2. 检查输入话题是否同步
rostopic hz /camera/color/image_raw
rostopic hz /camera/aligned_depth_to_color/image_raw
rostopic hz /camera/imu

# 3. 检查系统资源
htop
```

**解决方案**：
- 降低图像分辨率
- 减少特征点数量
- 使用更强的CPU
- 优化CLIO参数

### 问题C: TF跳变或不准确

**症状**：
- RViz中看到位姿跳变
- 轨迹不连续

**诊断**：
```bash
# 1. 录制数据用于离线分析
rosbag record /camera/color/image_raw /camera/aligned_depth_to_color/image_raw /camera/imu /tf -O debug.bag

# 2. 回放并可视化
rosbag play debug.bag
# 在另一个终端
rviz

# 3. 检查特征跟踪质量
# 在CLIO的可视化话题中查看
rosrun image_view image_view image:=/clio/feature_tracking
```

**可能原因**：
1. **光照变化剧烈** → 改善光照或调整相机曝光
2. **运动过快** → 降低运动速度或提高相机帧率
3. **特征点太少** → 检查场景纹理，增加特征点数量
4. **深度信息质量差** → 检查深度图，避免透明/反光物体
5. **IMU标定不准** → 重新标定IMU

### 问题D: 坐标系方向错误

**症状**：
- TF数据存在，但方向不对
- 位姿计算错误（例如上下颠倒）

**检查步骤**：
```bash
# 1. 查看静态TF
rostopic echo /tf_static

# 2. 检查每个坐标系的定义
# ROS标准：
# X: 前方（红色）
# Y: 左侧（绿色）
# Z: 上方（蓝色）

# 3. 在RViz中可视化坐标系
# 添加TF显示，检查各坐标系方向
```

**解决方案**：
- 重新标定相机-IMU外参
- 检查launch文件中的外参配置
- 使用 `static_transform_publisher` 调整

```bash
# 临时测试外参
rosrun tf static_transform_publisher 0 0 0.1 0 0 0 1 base_link camera_link 100
# 参数: x y z qx qy qz qw parent_frame child_frame period(ms)
```

## 第五步：完整测试流程

创建测试脚本 `test_clio_tf.sh`:

```bash
#!/bin/bash

echo "=== CLIO TF 诊断脚本 ==="
echo ""

# 1. 检查ROS核心
echo "1. 检查ROS Master..."
if rostopic list &>/dev/null; then
    echo "✓ ROS Master运行正常"
else
    echo "✗ ROS Master未运行，请先运行: roscore"
    exit 1
fi

# 2. 检查相机话题
echo ""
echo "2. 检查相机话题..."
if rostopic list | grep -q "/camera/color/image_raw"; then
    echo "✓ 彩色图像话题存在"
    COLOR_HZ=$(timeout 3 rostopic hz /camera/color/image_raw 2>&1 | grep "average rate" | awk '{print $3}')
    echo "  频率: $COLOR_HZ Hz"
else
    echo "✗ 彩色图像话题不存在"
fi

if rostopic list | grep -q "/camera/aligned_depth_to_color/image_raw"; then
    echo "✓ 深度图像话题存在"
    DEPTH_HZ=$(timeout 3 rostopic hz /camera/aligned_depth_to_color/image_raw 2>&1 | grep "average rate" | awk '{print $3}')
    echo "  频率: $DEPTH_HZ Hz"
else
    echo "✗ 深度图像话题不存在"
fi

# 3. 检查IMU话题
echo ""
echo "3. 检查IMU话题..."
if rostopic list | grep -q "/camera/imu"; then
    echo "✓ IMU话题存在"
    IMU_HZ=$(timeout 3 rostopic hz /camera/imu 2>&1 | grep "average rate" | awk '{print $3}')
    echo "  频率: $IMU_HZ Hz"
else
    echo "✗ IMU话题不存在"
fi

# 4. 检查CLIO节点
echo ""
echo "4. 检查CLIO节点..."
if rosnode list | grep -q "clio"; then
    CLIO_NODE=$(rosnode list | grep clio | head -1)
    echo "✓ CLIO节点运行中: $CLIO_NODE"
else
    echo "✗ CLIO节点未运行"
fi

# 5. 检查TF
echo ""
echo "5. 检查TF话题..."
if rostopic list | grep -q "^/tf$"; then
    echo "✓ /tf话题存在"
    TF_HZ=$(timeout 3 rostopic hz /tf 2>&1 | grep "average rate" | awk '{print $3}')
    echo "  频率: $TF_HZ Hz"
else
    echo "✗ /tf话题不存在"
fi

if rostopic list | grep -q "^/tf_static$"; then
    echo "✓ /tf_static话题存在"
else
    echo "✗ /tf_static话题不存在"
fi

# 6. 检查TF树
echo ""
echo "6. 生成TF树..."
timeout 5 rosrun tf view_frames
if [ -f frames.pdf ]; then
    echo "✓ TF树已生成: frames.pdf"
    echo "  请查看TF树结构是否完整"
else
    echo "✗ TF树生成失败"
fi

# 7. 测试特定TF变换
echo ""
echo "7. 测试odom->base_link变换..."
TF_TEST=$(timeout 3 rosrun tf tf_echo odom base_link 2>&1 | head -5)
if echo "$TF_TEST" | grep -q "Translation"; then
    echo "✓ TF变换正常"
    echo "$TF_TEST"
else
    echo "✗ TF变换失败"
    echo "$TF_TEST"
fi

echo ""
echo "=== 诊断完成 ==="
```

使用方法：
```bash
chmod +x test_clio_tf.sh
./test_clio_tf.sh
```

## 第六步：标定检查

如果以上都正常但TF还是有问题，很可能是标定问题。

### 6.1 检查相机内参

```bash
# 查看相机标定信息
rostopic echo /camera/color/camera_info -n 1

# 检查K矩阵（内参）是否合理
# K = [fx  0  cx]
#     [ 0 fy  cy]
#     [ 0  0   1]
```

### 6.2 检查外参

```bash
# 查看静态TF（外参）
rostopic echo /tf_static

# 或查看launch文件中的外参配置
cat your_clio.launch | grep -A10 "camera_to_base"
```

### 6.3 重新标定

如果标定有问题，使用Kalibr工具重新标定：

```bash
# 1. 安装Kalibr
# https://github.com/ethz-asl/kalibr

# 2. 采集标定数据
rosbag record /camera/color/image_raw /camera/imu -O calib_data.bag

# 3. 运行标定
kalibr_calibrate_imu_camera \
    --bag calib_data.bag \
    --cam camchain.yaml \
    --imu imu.yaml \
    --target april_6x6.yaml

# 4. 将标定结果更新到launch文件
```

## 常见配置错误示例

### 错误1：话题名称不匹配

```xml
<!-- 错误 -->
<remap from="/image" to="/camera/color/image"/>  <!-- 缺少_raw -->
<remap from="/depth" to="/camera/depth/image_raw"/>  <!-- 应该是aligned_depth_to_color -->

<!-- 正确 -->
<remap from="/image" to="/camera/color/image_raw"/>
<remap from="/depth" to="/camera/aligned_depth_to_color/image_raw"/>
```

### 错误2：坐标系名称不匹配

```xml
<!-- 错误 -->
<param name="base_frame" value="base_footprint"/>  <!-- CLIO使用base_link -->

<!-- 正确 -->
<param name="base_frame" value="base_link"/>
<param name="odom_frame" value="odom"/>
```

### 错误3：时间戳配置

```xml
<!-- 如果使用rosbag回放，需要 -->
<param name="use_sim_time" value="true"/>

<!-- 如果是实时运行 -->
<param name="use_sim_time" value="false"/>
```

## 快速修复建议

如果你急需让系统工作起来：

### 方案1：使用现成的TF发布器

```bash
# 如果CLIO输出odometry但不发布TF
rosrun robot_localization odometry_to_tf \
    odometry:=/clio/odometry \
    _odom_frame:=odom \
    _base_frame:=base_link
```

### 方案2：手动发布静态TF

```bash
# 如果只是缺少静态TF
rosrun tf static_transform_publisher 0 0 0.1 0 0 0 1 base_link camera_link 100 &
rosrun tf static_transform_publisher 0 0 0.05 0 0 0 1 base_link imu_link 100 &
```

### 方案3：使用简化配置

创建 `minimal_clio.launch`:
```xml
<launch>
  <!-- 相机 -->
  <include file="$(find realsense2_camera)/launch/rs_camera.launch"/>
  
  <!-- CLIO -->
  <node name="clio" pkg="clio" type="clio_node" output="screen">
    <remap from="/image" to="/camera/color/image_raw"/>
    <remap from="/depth" to="/camera/aligned_depth_to_color/image_raw"/>
    <remap from="/imu" to="/camera/imu"/>
    
    <param name="publish_tf" value="true"/>
    <param name="use_imu" value="true"/>
  </node>
</launch>
```

## 总结

按照以上步骤，你应该能够：
1. ✓ 确认输入源（RGBD + IMU）正常
2. ✓ 确认CLIO节点运行正常
3. ✓ 确认TF正常发布
4. ✓ 找到问题所在并修复

如果还有问题，请提供：
- `rostopic list` 输出
- `rosnode list` 输出
- `rosrun tf view_frames` 生成的frames.pdf
- CLIO节点的日志输出

这样可以更精确地定位问题。
