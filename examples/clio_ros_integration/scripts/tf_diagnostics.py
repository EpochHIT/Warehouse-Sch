#!/usr/bin/env python3
"""
CLIO TF Diagnostics Tool

诊断TF系统状态，帮助排查TF获取问题。

使用方法:
    rosrun clio_examples tf_diagnostics.py
"""

import rospy
import tf2_ros
from collections import defaultdict
import time


class TFDiagnostics:
    """TF诊断工具"""
    
    def __init__(self):
        """初始化"""
        rospy.init_node('tf_diagnostics', anonymous=False)
        
        # TF监听器
        self.tf_buffer = tf2_ros.Buffer()
        self.tf_listener = tf2_ros.TransformListener(self.tf_buffer)
        
        # 参数
        self.check_interval = rospy.get_param('~check_interval', 5.0)
        self.required_frames = rospy.get_param('~required_frames', 
                                               ['map', 'odom', 'base_link', 'camera_link'])
        
        # 统计
        self.transform_stats = defaultdict(lambda: {'count': 0, 'last_time': None})
        
        rospy.loginfo("=" * 60)
        rospy.loginfo("CLIO TF Diagnostics Tool")
        rospy.loginfo("=" * 60)
        
    def check_transform(self, source_frame, target_frame):
        """
        检查两个坐标系之间的变换
        
        Args:
            source_frame: 源坐标系
            target_frame: 目标坐标系
            
        Returns:
            (bool, str): (是否成功, 信息)
        """
        try:
            # 尝试获取最新变换
            transform = self.tf_buffer.lookup_transform(
                target_frame, 
                source_frame,
                rospy.Time(0),
                rospy.Duration(1.0)
            )
            
            # 计算延迟
            current_time = rospy.Time.now()
            transform_time = transform.header.stamp
            delay = (current_time - transform_time).to_sec()
            
            # 提取位置
            trans = transform.transform.translation
            rot = transform.transform.rotation
            
            # 更新统计
            key = f"{source_frame}->{target_frame}"
            self.transform_stats[key]['count'] += 1
            self.transform_stats[key]['last_time'] = current_time
            
            info = (
                f"✓ {source_frame} -> {target_frame}\n"
                f"  Position: [{trans.x:.3f}, {trans.y:.3f}, {trans.z:.3f}]\n"
                f"  Rotation: [{rot.x:.3f}, {rot.y:.3f}, {rot.z:.3f}, {rot.w:.3f}]\n"
                f"  Delay: {delay:.3f}s"
            )
            
            if delay > 0.5:
                info += " [WARNING: High delay!]"
            
            return True, info
            
        except (tf2_ros.LookupException, 
                tf2_ros.ConnectivityException,
                tf2_ros.ExtrapolationException) as e:
            info = f"✗ {source_frame} -> {target_frame}: {str(e)}"
            return False, info
    
    def check_all_frames(self):
        """检查所有必需的坐标系"""
        rospy.loginfo("\n" + "=" * 60)
        rospy.loginfo("Checking TF Transforms...")
        rospy.loginfo("=" * 60)
        
        # 获取所有可用的坐标系
        all_frames = self.tf_buffer.all_frames_as_string()
        rospy.loginfo("\nAvailable frames:")
        rospy.loginfo(all_frames)
        
        # 检查关键变换
        transforms_to_check = [
            ('base_link', 'odom'),
            ('camera_link', 'base_link'),
            ('imu_link', 'base_link'),
            ('camera_link', 'odom'),
        ]
        
        rospy.loginfo("\nChecking key transforms:")
        success_count = 0
        total_count = len(transforms_to_check)
        
        for source, target in transforms_to_check:
            success, info = self.check_transform(source, target)
            rospy.loginfo(f"\n{info}")
            if success:
                success_count += 1
        
        # 总结
        rospy.loginfo("\n" + "=" * 60)
        rospy.loginfo(f"Summary: {success_count}/{total_count} transforms available")
        rospy.loginfo("=" * 60)
        
        return success_count == total_count
    
    def check_topics(self):
        """检查相关话题"""
        rospy.loginfo("\nChecking topics...")
        
        topics_to_check = [
            '/camera/color/image_raw',
            '/camera/aligned_depth_to_color/image_raw',
            '/camera/imu',
            '/clio/odometry',
            '/tf',
            '/tf_static'
        ]
        
        published_topics = rospy.get_published_topics()
        published_topic_names = [topic[0] for topic in published_topics]
        
        for topic in topics_to_check:
            if topic in published_topic_names:
                # 获取话题类型
                topic_type = next((t[1] for t in published_topics if t[0] == topic), 'Unknown')
                rospy.loginfo(f"  ✓ {topic} ({topic_type})")
            else:
                rospy.logwarn(f"  ✗ {topic} NOT FOUND")
    
    def check_nodes(self):
        """检查相关节点"""
        rospy.loginfo("\nChecking nodes...")
        
        nodes_to_check = [
            'clio_node',
            'camera',
            'realsense2_camera',
        ]
        
        try:
            active_nodes = rospy.get_published_topics()  # This is a workaround
            # Better method would use rosnode.get_node_names() from rosnode module
            rospy.loginfo("  (Node checking requires rosnode API)")
        except Exception as e:
            rospy.logwarn(f"  Could not check nodes: {e}")
    
    def continuous_monitoring(self):
        """连续监控TF状态"""
        rospy.loginfo(f"\nStarting continuous monitoring (interval: {self.check_interval}s)")
        rospy.loginfo("Press Ctrl+C to stop\n")
        
        rate = rospy.Rate(1.0 / self.check_interval)
        
        while not rospy.is_shutdown():
            try:
                # 检查TF
                all_ok = self.check_all_frames()
                
                # 检查话题
                self.check_topics()
                
                # 状态指示
                if all_ok:
                    rospy.loginfo("\n✓ All systems nominal\n")
                else:
                    rospy.logwarn("\n⚠ Some systems have issues\n")
                
            except Exception as e:
                rospy.logerr(f"Error during monitoring: {e}")
            
            rate.sleep()
    
    def run_once(self):
        """运行一次诊断"""
        rospy.sleep(2.0)  # 等待系统稳定
        
        self.check_all_frames()
        self.check_topics()
        self.check_nodes()
        
        rospy.loginfo("\nDiagnostics complete!")
    
    def run(self):
        """运行诊断工具"""
        mode = rospy.get_param('~mode', 'continuous')
        
        if mode == 'once':
            self.run_once()
        else:
            self.continuous_monitoring()


def main():
    """主函数"""
    try:
        diagnostics = TFDiagnostics()
        diagnostics.run()
    except rospy.ROSInterruptException:
        pass
    except KeyboardInterrupt:
        rospy.loginfo("\nDiagnostics stopped by user")
    except Exception as e:
        rospy.logerr(f"Error: {e}")
        import traceback
        traceback.print_exc()


if __name__ == '__main__':
    main()
