import os

from ament_index_python.packages import get_package_share_directory
from launch import LaunchDescription
from launch.actions import IncludeLaunchDescription
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch_ros.actions import Node


def generate_launch_description():
    lidar_launch = os.path.join(
        get_package_share_directory('sllidar_ros2'), 'launch', 'sllidar_c1_launch.py')

    return LaunchDescription([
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
    ])
