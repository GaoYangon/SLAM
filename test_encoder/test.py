#!/usr/bin/env python
# -*- coding: utf-8 -*-

import rospy
import math
import time
import csv
import tf
from geometry_msgs.msg import Twist, Quaternion
from nav_msgs.msg import Odometry
from mecanum_driver.msg import EncoderData # 假设这是你的自定义消息

class MecanumCalibrator:
    def __init__(self):
        rospy.init_node('mecanum_calibration_node')
        
        # --- 配置参数 ---
        self.test_distance = 1.0       # 直线测试目标距离 (米)
        self.test_angle_deg = 360.0    # 旋转测试目标角度 (度)
        self.linear_speed = 0.2        # 直线速度 (m/s) - 麦轮不宜太慢，否则摩擦力模型不准
        self.angular_speed = 0.5       # 旋转速度 (rad/s)
        self.stabilize_time = 1.5      # 停止后的稳定等待时间 (秒)
        self.data_file = "calibration_results.csv"
        
        # --- 状态变量 ---
        self.cur_x = 0.0
        self.cur_y = 0.0
        self.cur_yaw = 0.0
        self.encoder_vals = None
        self.data_received = False
        
        # --- ROS 通信 ---
        self.cmd_pub = rospy.Publisher('/cmd_vel', Twist, queue_size=10)
        self.odom_sub = rospy.Subscriber('/odom', Odometry, self.odom_cb)
        # 如果没有 encoder topic 可以注释掉下面这行，不影响核心里程计校准
        self.enc_sub = rospy.Subscriber('/encoder_data', EncoderData, self.enc_cb)
        
        rospy.loginfo("Mecanum Calibrator Initialized. Waiting for data...")

    def odom_cb(self, msg):
        self.cur_x = msg.pose.pose.position.x
        self.cur_y = msg.pose.pose.position.y
        
        # 四元数转欧拉角 (Yaw)
        orientation = msg.pose.pose.orientation
        quaternion = (orientation.x, orientation.y, orientation.z, orientation.w)
        try:
            euler = tf.transformations.euler_from_quaternion(quaternion)
            self.cur_yaw = euler[2]
            self.data_received = True
        except Exception:
            pass

    def enc_cb(self, msg):
        self.encoder_vals = {
            'fl': msg.fl_encoder, 'fr': msg.fr_encoder,
            'rl': msg.rl_encoder, 'rr': msg.rr_encoder
        }

    def normalize_angle(self, angle):
        """将角度归一化到 [-pi, pi] 用于计算最小差值"""
        while angle > math.pi:
            angle -= 2.0 * math.pi
        while angle < -math.pi:
            angle += 2.0 * math.pi
        return angle

    def stop_robot(self):
        twist = Twist()
        self.cmd_pub.publish(twist)
        rospy.sleep(self.stabilize_time) # 等待完全停稳

    def wait_for_data_ready(self):
        rate = rospy.Rate(10)
        while not self.data_received and not rospy.is_shutdown():
            rospy.logwarn_throttle(2, "Waiting for /odom topic...")
            rate.sleep()
        rospy.loginfo("Odom data received!")

    def get_user_float(self, prompt):
        while not rospy.is_shutdown():
            try:
                val = input(prompt)
                return float(val)
            except ValueError:
                print("请输入有效的数字！")

    # --- 核心动作函数 ---

    def run_linear_test(self, axis='x'):
        """
        axis: 'x' (纵向/直行) 或 'y' (横向/平移)
        """
        axis_name = "纵向(X)" if axis == 'x' else "横向(Y)"
        rospy.loginfo(f"准备开始 {axis_name} 测试 - 目标: {self.test_distance}米")
        input(f"请确保机器人前方/侧方有足够空间，按 Enter 开始 {axis_name} 移动...")
        
        start_x, start_y = self.cur_x, self.cur_y
        
        twist = Twist()
        if axis == 'x':
            twist.linear.x = self.linear_speed
        else:
            twist.linear.y = self.linear_speed # 麦克纳姆轮横移
            
        rate = rospy.Rate(50) # 50Hz 控制频率
        moved_dist = 0.0
        
        # 运动循环
        while moved_dist < self.test_distance and not rospy.is_shutdown():
            self.cmd_pub.publish(twist)
            
            # 计算欧几里得距离 (这样即使跑偏也能算出总里程)
            # 但为了分离轴校准，我们主要关注对应轴的增量
            dx = self.cur_x - start_x
            dy = self.cur_y - start_y
            
            if axis == 'x':
                moved_dist = math.sqrt(dx**2 + dy**2) # 这里用全距离，防止严重跑偏导致永远不到终点
            else:
                moved_dist = math.sqrt(dx**2 + dy**2)
            
            rate.sleep()
            
        self.stop_robot()
        
        # 记录最终数据
        end_x, end_y = self.cur_x, self.cur_y
        
        # 计算 Odom 认为自己走的距离
        odom_dist_x = abs(end_x - start_x)
        odom_dist_y = abs(end_y - start_y)
        odom_total = math.sqrt(odom_dist_x**2 + odom_dist_y**2)
        
        print(f"\n=== {axis_name} 测试结束 ===")
        print(f"Odom X增量: {odom_dist_x:.4f} m")
        print(f"Odom Y增量: {odom_dist_y:.4f} m")
        print(f"Odom 总距离: {odom_total:.4f} m")
        
        actual = self.get_user_float(f"请输入实际测量的 {axis_name} 移动距离 (米): ")
        
        # 返回 (里程计读数, 实际读数)
        # 如果是X测试，我们主要对比 total 和 actual
        return odom_total, actual

    def run_angular_test(self):
        target_rad = math.radians(self.test_angle_deg)
        rospy.loginfo(f"准备开始 旋转(Yaw) 测试 - 目标: {self.test_angle_deg}度")
        input("按 Enter 开始旋转...")
        
        start_yaw = self.cur_yaw
        last_yaw = start_yaw
        total_rotated = 0.0
        
        twist = Twist()
        twist.angular.z = self.angular_speed
        
        rate = rospy.Rate(50)
        
        while total_rotated < target_rad and not rospy.is_shutdown():
            self.cmd_pub.publish(twist)
            
            # 使用增量累加，完美解决 -180 到 180 跳变问题
            current_yaw = self.cur_yaw
            delta = self.normalize_angle(current_yaw - last_yaw)
            total_rotated += abs(delta)
            last_yaw = current_yaw
            
            rate.sleep()
            
        self.stop_robot()
        
        odom_deg = math.degrees(total_rotated)
        print(f"\n=== 旋转测试结束 ===")
        print(f"Odom 累计角度: {odom_deg:.2f} 度")
        
        actual = self.get_user_float("请输入实际转过的角度 (度): ")
        
        return odom_deg, actual

    def save_to_csv(self, records):
        try:
            with open(self.data_file, 'w') as f:
                writer = csv.writer(f)
                writer.writerow(['Type', 'Odom_Value', 'Actual_Value', 'Ratio(Actual/Odom)'])
                for r in records:
                    ratio = r[2] / r[1] if r[1] != 0 else 0
                    writer.writerow([r[0], r[1], r[2], ratio])
            print(f"\n数据已保存至 {self.data_file}")
        except IOError as e:
            print(f"保存文件失败: {e}")

    def run(self):
        self.wait_for_data_ready()
        records = []
        
        try:
            # 1. 测试 X 轴
            print("\n--------------- 步骤 1/3: X轴 (纵向) 校准 ---------------")
            odom_x, act_x = self.run_linear_test('x')
            records.append(('Linear_X', odom_x, act_x))
            ratio_x = act_x / odom_x if odom_x != 0 else 0
            print(f"建议 X轴修正系数: {ratio_x:.5f}")
            
            # 2. 测试 Y 轴 (麦克纳姆轮特有)
            print("\n--------------- 步骤 2/3: Y轴 (横向) 校准 ---------------")
            odom_y, act_y = self.run_linear_test('y')
            records.append(('Linear_Y', odom_y, act_y))
            ratio_y = act_y / odom_y if odom_y != 0 else 0
            print(f"建议 Y轴修正系数: {ratio_y:.5f} (麦轮通常Y轴效率低，系数可能 > 1.0)")

            # 3. 测试 旋转
            print("\n--------------- 步骤 3/3: Angular (旋转) 校准 ---------------")
            odom_th, act_th = self.run_angular_test()
            records.append(('Angular', odom_th, act_th))
            ratio_th = act_th / odom_th if odom_th != 0 else 0
            print(f"建议 轮距/轮径 修正系数: {ratio_th:.5f}")
            
            self.save_to_csv(records)
            
            print("\n================ 总结 ================")
            print("如果 Actual > Odom (系数 > 1.0): 说明机器人跑得比里程计认为的远/快。")
            print("  -> 可能是轮子直径设小了，或者编码器分辨率设大了。")
            print("如果 Actual < Odom (系数 < 1.0): 说明机器人跑得慢，或者打滑严重。")
            print("对于麦克纳姆轮，Y轴系数通常与X轴不同，请分别在底层驱动中应用修正。")
            
        except KeyboardInterrupt:
            print("\n校准已中断")
            self.stop_robot()

if __name__ == "__main__":
    node = MecanumCalibrator()
    node.run()