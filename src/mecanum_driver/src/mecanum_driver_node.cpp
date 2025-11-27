#include <ros/ros.h>
#include <geometry_msgs/Twist.h>
#include <nav_msgs/Odometry.h>
#include <geometry_msgs/Quaternion.h>
#include <tf/transform_broadcaster.h>
#include <std_msgs/Header.h>
#include <mecanum_driver/EncoderData.h>
#include <vector>
#include <cstdint>
#include <termios.h>
#include <fcntl.h>
#include <unistd.h>
#include <thread>
#include <mutex>
#include <cmath>
#include <iomanip>
#include <diagnostic_msgs/DiagnosticArray.h>
#include <diagnostic_msgs/DiagnosticStatus.h>
#include <diagnostic_msgs/KeyValue.h>

// --- 辅助函数 ---

// float转4字节（小端模式）
void floatToBytes(float value, uint8_t* bytes) {
    uint32_t temp = *reinterpret_cast<uint32_t*>(&value);
    bytes[0] = temp & 0xFF;
    bytes[1] = (temp >> 8) & 0xFF;
    bytes[2] = (temp >> 16) & 0xFF;
    bytes[3] = (temp >> 24) & 0xFF;
}

// 字节转32位整数（小端模式）
int32_t bytesToInt32(const uint8_t* bytes) {
    return (int32_t)(bytes[0] | (bytes[1] << 8) | (bytes[2] << 16) | (bytes[3] << 24));
}

// Modbus CRC16 计算函数 (必须与下位机一致)
uint16_t calculateCRC(const uint8_t* data, size_t len) {
    uint16_t crc = 0xFFFF;
    for (size_t i = 0; i < len; i++) {
        crc ^= data[i];
        for (int j = 0; j < 8; j++) {
            if (crc & 0x0001) {
                crc >>= 1;
                crc ^= 0xA001;
            } else {
                crc >>= 1;
            }
        }
    }
    return crc;
}

class MecanumDriver {
private:
    ros::NodeHandle nh_;
    ros::NodeHandle private_nh_;

    // ROS通信
    ros::Subscriber cmd_vel_sub_;
    ros::Publisher encoder_pub_;
    ros::Publisher odom_pub_;
    ros::Publisher diag_pub_;
    tf::TransformBroadcaster odom_broadcaster_;

    // 串口配置
    std::string serial_port_;
    int baud_rate_;
    int modbus_slave_addr_;
    int serial_fd_;
    
    // 线程安全与缓冲区
    std::mutex serial_mutex_; // 保护串口写和缓冲区
    std::mutex odom_mutex_;   // 保护里程计状态变量
    std::vector<uint8_t> serial_buffer_;
    std::thread read_thread_;

    // 速度发送参数
    int modbus_start_addr_ = 0x00;
    const float VELOCITY_THRESHOLD = 0.001f; // 降低阈值，更灵敏
    float last_linear_x_ = 0.0f;
    float last_linear_y_ = 0.0f;
    float last_angular_z_ = 0.0f;

    // 编码器与里程计参数
    double wheel_radius_;
    double wheel_base_;
    double wheel_track_;
    int ticks_per_rev_;
    
    // 状态变量
    int32_t prev_fl_ticks_ = 0;
    int32_t prev_fr_ticks_ = 0;
    int32_t prev_rl_ticks_ = 0;
    int32_t prev_rr_ticks_ = 0;
    bool first_message_ = true;
    
    double x_ = 0.0, y_ = 0.0, theta_ = 0.0; // 需加锁保护
    
    ros::Time last_time_;
    ros::Time last_encoder_time_;
    bool data_valid_ = false;
    bool encoder_timeout_ = false;
    
    // 性能监控
    int encoder_count_ = 0;
    ros::Time last_diag_time_;
    int diag_interval_ = 2;

public:
    MecanumDriver() : private_nh_("~") {
        readParameters();

        cmd_vel_sub_ = nh_.subscribe("/cmd_vel", 10, &MecanumDriver::cmdVelCallback, this);
        encoder_pub_ = nh_.advertise<mecanum_driver::EncoderData>("encoder_data", 20);
        odom_pub_ = nh_.advertise<nav_msgs::Odometry>("odom", 50);
        diag_pub_ = nh_.advertise<diagnostic_msgs::DiagnosticArray>("/diagnostics", 1);

        if (!initSerial()) {
            ROS_ERROR("Serial initialization failed. Exiting.");
            ros::shutdown();
            return;
        }

        last_diag_time_ = ros::Time::now();
        last_encoder_time_ = ros::Time::now();
        last_time_ = ros::Time::now(); // 初始化时间，防止第一次dt过大

        read_thread_ = std::thread(&MecanumDriver::serialReadLoop, this);
        
        ROS_INFO("Mecanum driver initialized. Port: %s, Baud: %d", serial_port_.c_str(), baud_rate_);
    }

    ~MecanumDriver() {
        if (serial_fd_ != -1) close(serial_fd_);
        if (read_thread_.joinable()) read_thread_.join();
    }

    void readParameters() {
        private_nh_.param("serial_port", serial_port_, std::string("/dev/ttyUSB0"));
        private_nh_.param("baud_rate", baud_rate_, 115200);
        private_nh_.param("modbus_slave_addr", modbus_slave_addr_, 0x01);
        private_nh_.param("modbus_start_addr", modbus_start_addr_, 0x00);

        private_nh_.param("wheel_radius", wheel_radius_, 0.0375);
        private_nh_.param("wheel_base", wheel_base_, 0.12);
        private_nh_.param("wheel_track", wheel_track_, 0.16);
        private_nh_.param("ticks_per_rev", ticks_per_rev_, 1024);
    }

    bool initSerial() {
        serial_fd_ = open(serial_port_.c_str(), O_RDWR | O_NOCTTY | O_NDELAY);
        if (serial_fd_ == -1) {
            ROS_ERROR("Failed to open serial port: %s", serial_port_.c_str());
            return false;
        }

        struct termios options;
        tcgetattr(serial_fd_, &options);

        speed_t baud;
        switch (baud_rate_) {
            case 115200: baud = B115200; break;
            case 57600: baud = B57600; break;
            case 38400: baud = B38400; break;
            default: ROS_ERROR("Unsupported baud rate: %d", baud_rate_); return false;
        }
        cfsetispeed(&options, baud);
        cfsetospeed(&options, baud);

        options.c_cflag &= ~PARENB;
        options.c_cflag &= ~CSTOPB;
        options.c_cflag &= ~CSIZE;
        options.c_cflag |= CS8;
        options.c_cflag &= ~CRTSCTS;
        options.c_cflag |= (CLOCAL | CREAD);

        options.c_lflag &= ~(ICANON | ECHO | ECHOE | ISIG);
        options.c_oflag &= ~OPOST;
        options.c_iflag &= ~(IXON | IXOFF | IXANY);

        options.c_cc[VTIME] = 0; // 非阻塞
        options.c_cc[VMIN] = 0;

        tcflush(serial_fd_, TCIOFLUSH);
        tcsetattr(serial_fd_, TCSANOW, &options);
        return true;
    }

    void serialReadLoop() {
        const int BUFFER_SIZE = 64;
        uint8_t buffer[BUFFER_SIZE];
        
        while (ros::ok()) {
            ssize_t bytes_read = read(serial_fd_, buffer, BUFFER_SIZE);
            
            if (bytes_read > 0) {
                std::lock_guard<std::mutex> lock(serial_mutex_);
                serial_buffer_.insert(serial_buffer_.end(), buffer, buffer + bytes_read);
                
                // 收到数据立即尝试解析
                parseEncoderFrames();
            } else {
                // 没有数据时短暂休眠，避免CPU占用过高
                std::this_thread::sleep_for(std::chrono::milliseconds(2));
            }
        }
    }

    // --- 核心修改：滑动窗口解析器 ---
    void parseEncoderFrames() {
        const size_t FRAME_LEN = 21; // 下位机定义的固定帧长
        
        // 循环直到缓冲区不足一帧
        while (serial_buffer_.size() >= FRAME_LEN) {
            
            // 1. 检查帧头 [地址] [0x03] [0x10(字节数)]
            // 下位机代码: tx_buffer[2] = data_len = 16 (0x10)
            if (serial_buffer_[0] == modbus_slave_addr_ && 
                serial_buffer_[1] == 0x03 && 
                serial_buffer_[2] == 0x10) 
            {
                // 提取潜在的一帧
                std::vector<uint8_t> frame(serial_buffer_.begin(), serial_buffer_.begin() + FRAME_LEN);
                
                // 2. 校验 CRC (计算前19字节)
                uint16_t calc_crc = calculateCRC(frame.data(), 19);
                // 下位机 CRC 是小端: 低字节在前
                uint16_t recv_crc = frame[19] | (frame[20] << 8);
                
                if (calc_crc == recv_crc) {
                    // --- 校验成功 ---
                    processEncoderFrame(frame.data());
                    
                    // 移出这帧数据
                    serial_buffer_.erase(serial_buffer_.begin(), serial_buffer_.begin() + FRAME_LEN);
                    encoder_count_++;
                } else {
                    // --- 校验失败 ---
                    // 说明这只是偶然出现的帧头，或者是坏包
                    // 策略：只丢弃 1 个字节，继续滑动寻找下一个头
                    ROS_WARN_THROTTLE(2.0, "CRC Fail. Recv: %04X, Calc: %04X", recv_crc, calc_crc);
                    serial_buffer_.erase(serial_buffer_.begin());
                }
            } else {
                // 帧头不对，丢弃 1 个字节
                serial_buffer_.erase(serial_buffer_.begin());
            }
        }
        
        // 防御性清理：防止缓冲区无限膨胀
        if (serial_buffer_.size() > 1024) {
            ROS_WARN("Buffer overflow, clearing.");
            serial_buffer_.clear();
        }
    }

    void processEncoderFrame(uint8_t* frame) {
        // 协议偏移: [0:Addr][1:03][2:10][3-6:FL][7-10:FR][11-14:RL][15-18:RR]...
        int32_t fl_ticks = bytesToInt32(&frame[3]);
        int32_t fr_ticks = bytesToInt32(&frame[7]);
        int32_t rl_ticks = bytesToInt32(&frame[11]);
        int32_t rr_ticks = bytesToInt32(&frame[15]);

        if (!isEncoderDataValid(fl_ticks, fr_ticks, rl_ticks, rr_ticks)) {
            return;
        }

        updateOdometry(fl_ticks, fr_ticks, rl_ticks, rr_ticks);
        
        data_valid_ = true;
        last_encoder_time_ = ros::Time::now();
        encoder_timeout_ = false;
    }
    
    bool isEncoderDataValid(int32_t fl, int32_t fr, int32_t rl, int32_t rr) {
        // 增加阈值防止数据跳变
        if (std::abs(fl) > 2000000000 || std::abs(fr) > 2000000000) return false;
        return true;
    }

    void updateOdometry(int32_t fl_ticks, int32_t fr_ticks, int32_t rl_ticks, int32_t rr_ticks) {
        ros::Time current_time = ros::Time::now();
        
        if (first_message_) {
            prev_fl_ticks_ = fl_ticks;
            prev_fr_ticks_ = fr_ticks;
            prev_rl_ticks_ = rl_ticks;
            prev_rr_ticks_ = rr_ticks;
            last_time_ = current_time;
            first_message_ = false;
            return;
        }

        double dt = (current_time - last_time_).toSec();
        
        // 放宽 dt 限制，适应 20Hz 下位机
        if (dt <= 0.0 || dt > 0.5) { 
            ROS_WARN_THROTTLE(5.0, "Odom dt jump: %.3f", dt);
            last_time_ = current_time;
            return;
        }

        int32_t delta_fl = calculateDelta(fl_ticks, prev_fl_ticks_);
        int32_t delta_fr = calculateDelta(fr_ticks, prev_fr_ticks_);
        int32_t delta_rl = calculateDelta(rl_ticks, prev_rl_ticks_);
        int32_t delta_rr = calculateDelta(rr_ticks, prev_rr_ticks_);

        // 阈值设大，防止高速时误杀
        const int32_t MAX_DELTA = 40000; 
        if (abs(delta_fl) > MAX_DELTA || abs(delta_fr) > MAX_DELTA ||
            abs(delta_rl) > MAX_DELTA || abs(delta_rr) > MAX_DELTA) {
            ROS_WARN_THROTTLE(1.0, "Encoder jump detected!");
            return;
        }

        double wheel_circ = 2 * M_PI * wheel_radius_;
        double fl_d = (delta_fl * wheel_circ) / ticks_per_rev_;
        double fr_d = (delta_fr * wheel_circ) / ticks_per_rev_;
        double rl_d = (delta_rl * wheel_circ) / ticks_per_rev_;
        double rr_d = (delta_rr * wheel_circ) / ticks_per_rev_;

        // 麦轮运动学
        double L = wheel_base_ / 2.0;
        double W = wheel_track_ / 2.0;
        
        double vx = (fl_d + fr_d + rl_d + rr_d) / 4.0;
        double vy = (-fl_d + fr_d + rl_d - rr_d) / 4.0;
        double d_theta = (-fl_d + fr_d - rl_d + rr_d) / (4.0 * (L + W));

        vx /= dt;
        vy /= dt;
        double omega = d_theta / dt;

        // 更新位置 (加锁)
        {
            std::lock_guard<std::mutex> lock(odom_mutex_);
            double delta_x = (vx * cos(theta_) - vy * sin(theta_)) * dt;
            double delta_y = (vx * sin(theta_) + vy * cos(theta_)) * dt;
            
            x_ += delta_x;
            y_ += delta_y;
            theta_ += d_theta;
        }

        publishOdometry(vx, vy, omega, current_time);
        publishTF(current_time);
        
        // 发布 EncoderData 话题
        mecanum_driver::EncoderData enc_msg;
        enc_msg.header.stamp = current_time;
        enc_msg.fl_encoder = fl_ticks;
        enc_msg.fr_encoder = fr_ticks;
        enc_msg.rl_encoder = rl_ticks;
        enc_msg.rr_encoder = rr_ticks;
        encoder_pub_.publish(enc_msg);

        prev_fl_ticks_ = fl_ticks;
        prev_fr_ticks_ = fr_ticks;
        prev_rl_ticks_ = rl_ticks;
        prev_rr_ticks_ = rr_ticks;
        last_time_ = current_time;
    }

    int32_t calculateDelta(int32_t current, int32_t previous) {
        // 处理 int32 溢出回绕
        return current - previous; 
    }

    void publishOdometry(double vx, double vy, double omega, ros::Time time) {
        nav_msgs::Odometry odom;
        odom.header.stamp = time;
        odom.header.frame_id = "odom";
        odom.child_frame_id = "base_footprint";

        // 读取位置时加锁
        double temp_x, temp_y, temp_th;
        {
            std::lock_guard<std::mutex> lock(odom_mutex_);
            temp_x = x_;
            temp_y = y_;
            temp_th = theta_;
        }

        odom.pose.pose.position.x = temp_x;
        odom.pose.pose.position.y = temp_y;
        odom.pose.pose.orientation = tf::createQuaternionMsgFromYaw(temp_th);

        odom.twist.twist.linear.x = vx;
        odom.twist.twist.linear.y = vy;
        odom.twist.twist.angular.z = omega;

        // 协方差: 麦轮Y轴和Yaw轴误差较大，给大一点
        odom.pose.covariance[0] = 0.01;  // x
        odom.pose.covariance[7] = 0.05;  // y (麦轮易打滑)
        odom.pose.covariance[35] = 0.05; // theta (易飘)
        odom.twist.covariance[0] = 0.01;
        odom.twist.covariance[7] = 0.05;
        odom.twist.covariance[35] = 0.05;

        odom_pub_.publish(odom);
    }

    void publishTF(ros::Time time) {
        geometry_msgs::TransformStamped odom_trans;
        
        // 【关键修正】Extrapolation Error 修复：给予 0.05s 的未来时间戳
        odom_trans.header.stamp = time + ros::Duration(0.05);
        
        odom_trans.header.frame_id = "odom";
        odom_trans.child_frame_id = "base_footprint";

        double temp_x, temp_y, temp_th;
        {
            std::lock_guard<std::mutex> lock(odom_mutex_);
            temp_x = x_;
            temp_y = y_;
            temp_th = theta_;
        }

        odom_trans.transform.translation.x = temp_x;
        odom_trans.transform.translation.y = temp_y;
        odom_trans.transform.rotation = tf::createQuaternionMsgFromYaw(temp_th);

        odom_broadcaster_.sendTransform(odom_trans);
    }

    void publishDiagnostics() {
        // ... (保持原有逻辑) ...
        // 略微简化，仅核心逻辑
        diagnostic_msgs::DiagnosticArray diag_array;
        diagnostic_msgs::DiagnosticStatus status;
        status.name = "Mecanum Driver";
        status.hardware_id = serial_port_;
        status.level = (ros::Time::now() - last_encoder_time_).toSec() > 0.5 ? 
                       diagnostic_msgs::DiagnosticStatus::ERROR : diagnostic_msgs::DiagnosticStatus::OK;
        
        status.message = status.level == diagnostic_msgs::DiagnosticStatus::OK ? "OK" : "Timeout";
        diag_array.status.push_back(status);
        diag_pub_.publish(diag_array);
        
        encoder_count_ = 0;
        last_diag_time_ = ros::Time::now();
    }

    void sendModbusFrame(const std::vector<uint8_t>& frame) {
        std::lock_guard<std::mutex> lock(serial_mutex_);
        write(serial_fd_, frame.data(), frame.size());
    }

    void cmdVelCallback(const geometry_msgs::Twist::ConstPtr& msg) {
        float linear_x = msg->linear.x;
        float linear_y = msg->linear.y;
        float angular_z = msg->angular.z;

        // 【关键修正】强制处理 0.0 速度，防止无法停车
        bool is_stop = (std::abs(linear_x) < 1e-4 && std::abs(linear_y) < 1e-4 && std::abs(angular_z) < 1e-4);
        
        if (!is_stop && 
            fabs(linear_x - last_linear_x_) < VELOCITY_THRESHOLD &&
            fabs(linear_y - last_linear_y_) < VELOCITY_THRESHOLD &&
            fabs(angular_z - last_angular_z_) < VELOCITY_THRESHOLD) {
            return;
        }

        last_linear_x_ = linear_x;
        last_linear_y_ = linear_y;
        last_angular_z_ = angular_z;

        std::vector<uint8_t> frame;
        uint8_t x_bytes[4], y_bytes[4], z_bytes[4];
        floatToBytes(linear_x, x_bytes);
        floatToBytes(linear_y, y_bytes);
        floatToBytes(angular_z, z_bytes);

        frame.push_back(modbus_slave_addr_);
        frame.push_back(0x10); // 功能码
        frame.push_back((modbus_start_addr_ >> 8) & 0xFF);
        frame.push_back(modbus_start_addr_ & 0xFF);
        frame.push_back(0x00); frame.push_back(0x06); // 寄存器数量(假设下位机解析为6个寄存器/12字节)
        frame.push_back(0x0C); // 字节数 12
        frame.insert(frame.end(), x_bytes, x_bytes + 4);
        frame.insert(frame.end(), y_bytes, y_bytes + 4);
        frame.insert(frame.end(), z_bytes, z_bytes + 4);

        uint16_t crc = calculateCRC(frame.data(), frame.size());
        frame.push_back(crc & 0xFF);
        frame.push_back((crc >> 8) & 0xFF);

        sendModbusFrame(frame);
    }

    void spin() {
        ros::Rate rate(50); // 主循环 50Hz
        while (ros::ok()) {
            ros::spinOnce();
            
            double time_since = (ros::Time::now() - last_encoder_time_).toSec();
            if (time_since > 0.5) { // 超过0.5秒没数据才报警
                if (!encoder_timeout_) {
                    ROS_WARN("Encoder timeout: %.2f sec", time_since);
                    encoder_timeout_ = true;
                }
                data_valid_ = false;
                
                // 超时发布空 Odom 保持 TF 树不断
                ros::Time now = ros::Time::now();
                publishOdometry(0,0,0, now);
                publishTF(now);
            }
            
            if ((ros::Time::now() - last_diag_time_).toSec() >= diag_interval_) {
                publishDiagnostics();
            }
            rate.sleep();
        }
    }
};

int main(int argc, char** argv) {
    ros::init(argc, argv, "mecanum_driver_node");
    MecanumDriver driver;
    driver.spin();
    return 0;
}