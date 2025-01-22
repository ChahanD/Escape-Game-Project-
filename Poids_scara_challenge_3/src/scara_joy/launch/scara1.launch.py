import os
from ament_index_python.packages import get_package_share_directory

from launch import LaunchDescription
from launch.actions import ExecuteProcess, DeclareLaunchArgument, IncludeLaunchDescription, RegisterEventHandler
from launch.event_handlers import OnProcessExit
from launch.launch_description_sources import PythonLaunchDescriptionSource
from launch.substitutions import LaunchConfiguration

from launch_ros.actions import Node


import xacro


def generate_launch_description():

    # Specify the name of the package and path to xacro file within the package
    pkg_name = 'scara_cpe_description'
    controll_config = 'config/scara_controller.yaml'
    file_subpath = 'urdf/scara_cpe.urdf.xacro'
    
    config_file = 'config/scara_cpe.rviz'
    rviz_config = os.path.join(get_package_share_directory('scara_cpe_description'), config_file)

    # Use xacro to process the file
    xacro_file = os.path.join(get_package_share_directory(pkg_name),file_subpath)
    controll_file = os.path.join(get_package_share_directory(pkg_name),controll_config)
    robot_description_raw = xacro.process_file(xacro_file).toxml()


    # Configure the node
    joy = Node(
        package='joy',
        executable='joy_node',
    )

    scara_joy = Node(
        package='scara_joy',
        executable='joy_scara',
    )
  
    emagnet = Node(
        package="scara_joy",
        executable="emagnet",
    )

    # Run the node
    return LaunchDescription([
        joy,
        scara_joy,
        emagnet,
    ])
