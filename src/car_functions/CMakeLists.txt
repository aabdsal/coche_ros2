cmake_minimum_required(VERSION 3.10)
project(car_functions)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(std_msgs REQUIRED)
find_package(car_interfaces REQUIRED)

add_executable(nodo_central src/nodo_central.cpp)
add_executable(gestor_coche src/gestor_coche.cpp)
add_executable(nodo_comandos src/nodo_comandos.cpp)

ament_target_dependencies(
    nodo_central 
    rclcpp 
    geometry_msgs 
    car_interfaces
    std_msgs
)
ament_target_dependencies(
    gestor_coche 
    rclcpp 
    geometry_msgs 
    car_interfaces
)

ament_target_dependencies(
    nodo_comandos
    rclcpp
    geometry_msgs
    std_msgs
)

install(TARGETS
  nodo_central
  gestor_coche
  nodo_comandos
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()
