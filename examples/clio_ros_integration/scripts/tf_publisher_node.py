#!/usr/bin/env python3
"""
CLIO TF Publisher Node

从CLIO输出的里程计消息（nav_msgs/Odometry）发布TF变换。
如果CLIO本身不发布TF，使用此节点。

使用方法:
    rosrun clio_examples tf_publisher_node.py
"""

import rospy
import tf2_ros
from geometry_msgs.msg import TransformStamped
from nav_msgs.msg import Odometry


class CLIOTFPublisher:
    """CLIO TF发布器"""
    
    def __init__(self):
        """初始化节点"""
        rospy.init_node('clio_tf_publisher', anonymous=False)
        
        # 参数
        self.odometry_topic = rospy.get_param('~odometry_topic', '/clio/odometry')
        self.odom_frame = rospy.get_param('~odom_frame', 'odom')
        self.base_frame = rospy.get_param('~base_frame', 'base_link')
        self.publish_rate = rospy.get_param('~publish_rate', 0)  # 0表示根据odometry频率
        
        # TF broadcaster
        self.tf_broadcaster = tf2_ros.TransformBroadcaster()
        
        # 统计
        self.msg_count = 0
        self.last_print_time = rospy.Time.now()
        
        # 订阅里程计
        rospy.Subscriber(
            self.odometry_topic, 
            Odometry, 
            self.odometry_callback,
            queue_size=10
        )
        
        rospy.loginfo("CLIO TF Publisher initialized")
        rospy.loginfo(f"  Odometry topic: {self.odometry_topic}")
        rospy.loginfo(f"  Publishing TF: {self.odom_frame} -> {self.base_frame}")
        
    def odometry_callback(self, msg):
        """
        处理里程计消息并发布TF
        
        Args:
            msg (nav_msgs/Odometry): 里程计消息
        """
        # 创建TF消息
        t = TransformStamped()
        
        # 设置时间戳和坐标系
        t.header.stamp = msg.header.stamp
        t.header.frame_id = self.odom_frame
        t.child_frame_id = self.base_frame
        
        # 从里程计中提取位姿
        t.transform.translation.x = msg.pose.pose.position.x
        t.transform.translation.y = msg.pose.pose.position.y
        t.transform.translation.z = msg.pose.pose.position.z
        
        t.transform.rotation.x = msg.pose.pose.orientation.x
        t.transform.rotation.y = msg.pose.pose.orientation.y
        t.transform.rotation.z = msg.pose.pose.orientation.z
        t.transform.rotation.w = msg.pose.pose.orientation.w
        
        # 发布TF
        self.tf_broadcaster.sendTransform(t)
        
        # 统计和日志
        self.msg_count += 1
        current_time = rospy.Time.now()
        if (current_time - self.last_print_time).to_sec() > 5.0:
            hz = self.msg_count / 5.0
            rospy.loginfo(f"Publishing TF at {hz:.1f} Hz")
            self.msg_count = 0
            self.last_print_time = current_time
    
    def run(self):
        """运行节点"""
        rospy.spin()


def main():
    """主函数"""
    try:
        publisher = CLIOTFPublisher()
        publisher.run()
    except rospy.ROSInterruptException:
        pass
    except Exception as e:
        rospy.logerr(f"Error in TF publisher: {e}")
        import traceback
        traceback.print_exc()


if __name__ == '__main__':
    main()
