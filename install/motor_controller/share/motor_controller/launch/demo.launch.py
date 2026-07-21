from launch import LaunchDescription
from launch_ros.actions import Node


def generate_launch_description():

    return LaunchDescription([

        # Start Joint Listener
        Node(
            package="motor_controller",
            executable="joint_listener",
            name="joint_listener"
        ),

        # Start Joint Monitor
        Node(
            package="motor_controller",
            executable="joint_monitor",
            name="joint_monitor"
        ),

        # Start Parameter Demo
        Node(
            package="motor_controller",
            executable="parameter_demo",
            name="parameter_demo"
        )

    ])