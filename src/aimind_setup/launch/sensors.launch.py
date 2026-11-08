import os

from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch.actions import DeclareLaunchArgument, IncludeLaunchDescription
from launch.conditions import IfCondition
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch.substitutions import LaunchConfiguration
from launch_ros.actions import Node
from launch_ros.parameter_descriptions import ParameterValue


def generate_launch_description():
    lidar_launch = os.path.join(
        get_package_share_directory('sllidar_ros2'), 'launch', 'sllidar_c1_launch.py')

    return LaunchDescription([
        DeclareLaunchArgument('use_imu_filter', default_value='true'),
        DeclareLaunchArgument('imu_publish_tf', default_value='true'),
        Node(
            package='v4l2_camera',
            executable='v4l2_camera_node',
            parameters=[{'video_device': '/dev/video0',
                         'camera_frame_id': 'camera_optical',
                         'camera_info_url': 'file://' + get_package_share_directory('aimind_setup') + '/config/camera.yaml'}],
            output='screen',
        ),
        IncludeLaunchDescription(PythonLaunchDescriptionSource(lidar_launch)),
        Node(
            package='tf2_ros',
            executable='static_transform_publisher',
            arguments=['--x', '0.18', '--y', '0.0', '--z', '0.17',
                        '--yaw', '3.14159',
                        '--frame-id', 'base_link', '--child-frame-id', 'laser'],
        ),
        Node(
            package='tf2_ros',
            executable='static_transform_publisher',
            arguments=['--x', '0.26', '--z', '0.12',
                       '--frame-id', 'base_link', '--child-frame-id', 'camera_link'],
        ),
        Node(
            package='tf2_ros',
            executable='static_transform_publisher',
            arguments=['--roll', '-1.5708', '--yaw', '-1.5708',
                       '--frame-id', 'camera_link', '--child-frame-id', 'camera_optical'],
        ),
        Node(
            package='aimind_sensors',
            executable='imu_node',
            parameters=[{'device': '/dev/i2c-1', 'frame_id': 'imu_link'}],
            output='screen',
        ),
        Node(
            package='imu_filter_madgwick',
            executable='imu_filter_madgwick_node',
            parameters=[{
                'use_mag': False,
                'publish_tf': ParameterValue(LaunchConfiguration('imu_publish_tf'), value_type=bool),
                'reverse_tf': True,
            }],
            condition=IfCondition(LaunchConfiguration('use_imu_filter')),
        ),
        Node(
            package='tf2_ros',
            executable='static_transform_publisher',
            arguments=['--x', '0.095', '--y', '0.03', '--z', '0.09',
                       '--yaw', '3.14159',
                       '--frame-id', 'base_link', '--child-frame-id', 'imu_link'],
        ),
    ])
