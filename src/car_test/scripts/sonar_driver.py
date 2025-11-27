#!/usr/bin/env python
# -*- coding: utf-8 -*-

import rospy
import serial
import struct
from sensor_msgs.msg import Range

class MultiSonarDriver:
    def __init__(self):
        rospy.init_node('multi_sonar_driver')

        # --- 配置 ---
        port = rospy.get_param('~serial_port', '/dev/ttyUSB2') # 注意不要和底盘冲突
        baud = rospy.get_param('~baud_rate', 115200)
        
        # 初始化4个发布者
        self.pub_front = rospy.Publisher('/sonar/front', Range, queue_size=5)
        self.pub_back  = rospy.Publisher('/sonar/back',  Range, queue_size=5)
        self.pub_left  = rospy.Publisher('/sonar/left',  Range, queue_size=5)
        self.pub_right = rospy.Publisher('/sonar/right', Range, queue_size=5)

        try:
            self.ser = serial.Serial(port, baud, timeout=0.1)
            rospy.loginfo("Sonar Serial Connected: %s", port)
        except Exception as e:
            rospy.logerr("Could not open sonar serial: %s", e)
            return

        self.buffer = b''
        self.run()

    def create_range_msg(self, distance_mm, frame_id):
        msg = Range()
        msg.header.stamp = rospy.Time.now()
        msg.header.frame_id = frame_id
        msg.radiation_type = Range.ULTRASOUND
        msg.field_of_view = 0.52  # 30度
        msg.min_range = 0.02      # 2cm
        msg.max_range = 2.0       # 2m
        # 转换单位 mm -> m
        msg.range = distance_mm / 1000.0
        
        # 【关键修改】增加最小距离过滤
        # 如果距离小于 5cm (0.05m)，通常是噪音或者看地了，强制设为无穷大(无障碍)
        if msg.range < 0.05:  
             msg.range = float('inf')

        # 简单的过滤：如果超量程，设为无穷大或最大值，避免costmap无法清除
        if msg.range >= 2.0 or msg.range <= 0.0:
             msg.range = float('inf') 
        
        return msg

    def run(self):
        rate = rospy.Rate(50) # 循环读取频率高一点
        while not rospy.is_shutdown():
            try:
                # 读取串口所有数据拼接到缓冲区
                if self.ser.in_waiting:
                    self.buffer += self.ser.read(self.ser.in_waiting)
                
                # 寻找帧头 0xAA 0x55
                while len(self.buffer) >= 11:
                    # 检查头
                    if self.buffer[0] == 0xAA and self.buffer[1] == 0x55:
                        # 提取一帧
                        frame = self.buffer[0:11]
                        
                        # 校验和
                        calc_sum = sum(frame[2:10]) & 0xFF
                        recv_sum = frame[10]
                        
                        if calc_sum == recv_sum:
                            # 解析数据 (大端模式)
                            d_f = (frame[2] << 8) | frame[3]
                            d_b = (frame[4] << 8) | frame[5]
                            d_l = (frame[6] << 8) | frame[7]
                            d_r = (frame[8] << 8) | frame[9]
                            
                            # 发布话题
                            self.pub_front.publish(self.create_range_msg(d_f, "sonar_front_link"))
                            self.pub_back.publish(self.create_range_msg(d_b,  "sonar_back_link"))
                            self.pub_left.publish(self.create_range_msg(d_l,  "sonar_left_link"))
                            self.pub_right.publish(self.create_range_msg(d_r, "sonar_right_link"))
                            
                            # 移出缓冲区
                            self.buffer = self.buffer[11:]
                        else:
                            rospy.logwarn("Sonar Checksum Failed")
                            # 校验失败，滑动一个字节
                            self.buffer = self.buffer[1:]
                    else:
                        # 帧头不对，滑动一个字节继续找
                        self.buffer = self.buffer[1:]
                        
                rate.sleep()
                
            except Exception as e:
                rospy.logerr("Serial Read Error: %s", e)
                rospy.sleep(1)

if __name__ == '__main__':
    try:
        MultiSonarDriver()
    except rospy.ROSInterruptException:
        pass