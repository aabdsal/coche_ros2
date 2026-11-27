from launch import LaunchDescription
from launch_ros.actions import Node

def generate_launch_description():
    ld = LaunchDescription()
    
    gestor_coche = Node(
        package="car_functions",
        executable="gestor_coche",
        output="screen",
    )

    nodo_central = Node(
        package="car_functions",
        executable="nodo_central",
        output="screen",
    )

    nodo_comandos = Node(
        package="car_functions",
        executable="nodo_comandos",
        output="screen",
    )

    ld.add_action(gestor_coche)
    ld.add_action(nodo_central)
    ld.add_action(nodo_comandos)

    return ld