cmake_minimum_required(VERSION 3.8)
project(aimind_sensors)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(sensor_msgs REQUIRED)

if(BUILD_TESTING)
  find_package(ament_lint_auto REQUIRED)
  # the following line skips the linter which checks for copyrights
  # comment the line when a copyright and license is added to all source files
  set(ament_cmake_copyright_FOUND TRUE)
  # the following line skips cpplint (only works in a git repo)
  # comment the line when this package is in a git repo and when
  # a copyright and license is added to all source files
  set(ament_cmake_cpplint_FOUND TRUE)
  ament_lint_auto_find_test_dependencies()
endif()

add_executable(camera_read_node src/camera_read_node.cpp)
add_executable(lidar_read_node src/lidar_read_node.cpp)
ament_target_dependencies(camera_read_node rclcpp sensor_msgs)
ament_target_dependencies(lidar_read_node rclcpp sensor_msgs)
add_library(mpu6500 src/mpu6500.cpp)
target_include_directories(mpu6500 PUBLIC include)

add_executable(imu_test src/imu_test.cpp)
target_link_libraries(imu_test mpu6500)

add_executable(imu_node src/imu_node.cpp)
ament_target_dependencies(imu_node rclcpp sensor_msgs)
target_link_libraries(imu_node mpu6500)

install(TARGETS camera_read_node lidar_read_node imu_test imu_node DESTINATION lib/${PROJECT_NAME})

ament_package()
