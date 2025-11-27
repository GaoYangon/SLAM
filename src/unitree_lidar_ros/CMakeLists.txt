cmake_minimum_required(VERSION 3.5.0)
project(unitree_lidar_ros)

# --- 设置编译选项 ---
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --- 查找依赖包 ---
find_package(PCL REQUIRED QUIET)
find_package(catkin REQUIRED COMPONENTS
  tf
  roscpp
  rospy
  pcl_conversions
  std_msgs
  sensor_msgs
  geometry_msgs
  nav_msgs
  message_generation
  visualization_msgs
)

# --- 设置头文件目录 ---
# 我们已经把SDK头文件复制过来了，所以只需要包含本包的include目录即可
include_directories(
  include
  ${catkin_INCLUDE_DIRS}
  ${PCL_INCLUDE_DIRS}
)

# --- 声明Catkin包信息 ---
catkin_package(
  INCLUDE_DIRS include
  CATKIN_DEPENDS roscpp rospy std_msgs sensor_msgs
)

# --- 创建可执行文件 ---
add_executable(unitree_lidar_ros_node src/unitree_lidar_ros_node.cpp)


# --- 【【【终极硬编码路径！！！】】】 ---
# 直接提供库文件的绝对路径，不再使用任何变量
target_link_libraries(unitree_lidar_ros_node
  ${catkin_LIBRARIES}
  ${PCL_LIBRARIES}
  /home/orangepi/SDK/unilidar_sdk2/unitree_lidar_sdk/lib/aarch64/libunilidar_sdk2.a
)