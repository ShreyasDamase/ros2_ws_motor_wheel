from launch import LaunchDescription
from launch.actions import IncludeLaunchDescription
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch_ros.actions import Node
from ament_index_python.packages import get_package_share_directory

import os


def generate_launch_description():

    # Package path
    pkg_motor = get_package_share_directory("motor_description")

    # URDF path
    urdf_file = os.path.join(
        pkg_motor,
        "urdf",
        "motor.urdf"
    )

    # Read URDF
    with open(urdf_file, "r") as file:
        robot_description = file.read()

    # Start Gazebo
    gazebo = IncludeLaunchDescription(
        PythonLaunchDescriptionSource(
            os.path.join(
                get_package_share_directory("ros_gz_sim"),
                "launch",
                "gz_sim.launch.py",
            )
        )
    )

    # Robot State Publisher
    robot_state_publisher = Node(
        package="robot_state_publisher",
        executable="robot_state_publisher",
        output="screen",
        parameters=[
            {
                "robot_description": robot_description
            }
        ]
    )

    # Spawn Robot
     
    spawn_robot = Node(
    package="ros_gz_sim",
    executable="create",
    output="screen",
    arguments=[
        "-topic", "robot_description",
        "-name", "motor",
        "-z", "0.5"
    ]
)

    return LaunchDescription([
        gazebo,
        robot_state_publisher,
        spawn_robot,
    ])