#include "rclcpp/rclcpp.hpp"
#include "car_interfaces/srv/permiso.hpp"

using namespace std::placeholders;
using Permiso = car_interfaces::srv::Permiso;

class GestorCoche : public rclcpp::Node
{
public:
    GestorCoche() : Node("gestor_coche")
    {
                
        check_car_service = this->create_service<Permiso>(
            "check_permiso", std::bind(&GestorCoche::callbacCheckPermision, this, _1, _2));
        RCLCPP_INFO(this->get_logger(), "Gestor coche has been started.");
    }

private:

    void callbacCheckPermision(const Permiso::Request::SharedPtr request, 
                              const Permiso::Response::SharedPtr response)
    {
        if(request->peticion == "permiso")
        {
            response->respuesta = true;
            response->mensaje = "Permiso concedido";
        }
        else
        {
            response->respuesta = false;
            response->mensaje = "Permiso denegado";
        }
        RCLCPP_INFO(this->get_logger(), "Petición recibida: %s", request->peticion.c_str());
        RCLCPP_INFO(this->get_logger(), "Respuesta: %s", response->mensaje.c_str());
    }

    rclcpp::Service<Permiso>::SharedPtr check_car_service;
};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<GestorCoche>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}