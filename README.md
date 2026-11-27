# Implementación de un coche autónomo con ROS 2

Proyecto desarrollado para practicar los fundamentos de ROS 2, realizado como parte de mi formación en la **Academia de TARS**.

## Características implementadas

* **Comunicación por tópicos:** Publicadores y suscriptores para el envío de comandos y estado del vehículo.
* **Servicios personalizados:** Arquitectura cliente/servidor mediante la creación de una interfaz propia (`.srv`) para la gestión de permisos.
* **Timers:** Ejecución periódica de tareas y control de frecuencias.
* **ros2_control:** Gestión y control de los actuadores/ruedas del coche.
* **Modelado URDF:** Descripción física y cinemática del vehículo.
* **Launch files y YAML:** Automatización del arranque de nodos y configuración de parámetros externos.

### Comandos para que funcione todo

```bash
ros2 launch car_controller display.launch.py

ros2 launch car_bringup car.launch.py

ros2 run car_teleop teleop

ros2 topic pub --once /emergency_stop /std_msgs/msg/Bool "{data: true}" # true o false

ros2 topic pub --once /comandos_text std_msgs/msg/String "{data: "atras"}" # delante atras izquierda derecha
```
