cmake_minimum_required(VERSION 3.6)
project(mecanum_driver)

## Compile as C++11, supported in ROS Kinetic and newer
add_compile_options(-std=c++11)

## Find catkin macros and libraries
find_package(catkin REQUIRED COMPONENTS
  roscpp
  geometry_msgs
  nav_msgs
  tf
  std_msgs
  message_generation
)

## Generate messages in the 'msg' folder
add_message_files(
  FILES
  EncoderData.msg
)

## Generate added messages and services with any dependencies listed here
generate_messages(
  DEPENDENCIES
  std_msgs
)

## Catkin specific configuration
catkin_package(
  CATKIN_DEPENDS roscpp geometry_msgs nav_msgs tf std_msgs message_runtime
)

## Include directories
include_directories(
  ${catkin_INCLUDE_DIRS}
)

## Declare a C++ executable
add_executable(mecanum_driver_node src/mecanum_driver_node.cpp)

## Add dependencies to the executable
add_dependencies(mecanum_driver_node ${${PROJECT_NAME}_EXPORTED_TARGETS} ${catkin_EXPORTED_TARGETS})

## Specify libraries to link a library or executable target against
target_link_libraries(mecanum_driver_node
  ${catkin_LIBRARIES}
)