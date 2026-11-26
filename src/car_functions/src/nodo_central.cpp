#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist_stamped.hpp"
#include "std_msgs/msg/bool.hpp"
#include "car_interfaces/srv/permiso.hpp"

using namespace std::chrono_literals;
using namespace std::placeholders;

using TwistStamped = geometry_msgs::msg::TwistStamped;
using Bool = std_msgs::msg::Bool;
using Permiso = car_interfaces::srv::Permiso;

class NodoCentral : public rclcpp::Node
{
    
public:
    NodoCentral() : Node("nodo_central")
    {
        timer_ = 0.1;
        timer_client_ = 10;

        emergencia = false;
        hayPermiso = false;

        sub_teleop_vel_ = this->create_subscription<TwistStamped>("/teleop_vel", 10,
        std::bind(&NodoCentral::callbackTeleopVel, this, _1));

        sub_comandos_ = this->create_subscription<TwistStamped>("/comandos_vel", 10,
        std::bind(&NodoCentral::callbackComandos, this, _1));

        sub_boton_emergencia_ = this->create_subscription<Bool>("/emergency_stop", 10,
        std::bind(&NodoCentral::callbackEmergencia, this, _1));

        pub_coche_ = 
        this-> create_publisher<TwistStamped>("/ackermann_steering_controller/reference", 10);
        
        prioridad_timer_ = this->create_wall_timer(std::chrono::duration<double>(timer_), 
        std::bind(&NodoCentral::gestionarPrioridad, this));
        
        client_ = this->create_client<Permiso>("check_permiso");

        client_timer_ = this->create_wall_timer(std::chrono::duration<double>(timer_client_), 
        std::bind(&NodoCentral::sendRequest, this));

        RCLCPP_INFO(this->get_logger(), "Nodo central has been started.");
    }

    void sendRequest()
    {
        if(!client_->wait_for_service(1s))
        {
            RCLCPP_WARN(this->get_logger(), "Servicio check_permiso no disponible");
            return;
        }
    
        auto request = std::make_shared<Permiso::Request>();
        request->peticion = "permiso";
        client_->async_send_request(request, 
            std::bind(&NodoCentral::callbackRespuesta, this, _1));
    }
private:

    void callbackRespuesta(rclcpp::Client<Permiso>::SharedFuture future)
    {
        auto respuesta = future.get();
        hayPermiso = respuesta->respuesta;

        if(!hayPermiso)
        {
            publicarParada();
        }
        RCLCPP_INFO(this->get_logger(), "Respuesta %s", respuesta->mensaje.c_str());
    }

    void publicarParada()
    {
        TwistStamped twist;
        twist.twist.linear.x = 0.0;
        twist.twist.angular.z = 0.0;
        twist.header.stamp = this->now();

        pub_coche_->publish(twist);
    }

    void gestionarPrioridad()
    {
        if (emergencia) 
        {
            return;
        }

        if (!hayPermiso) 
        {
            publicarParada();
            return;
        }

        rclcpp::Duration reciente = rclcpp::Duration::from_seconds(0.5);

        TwistStamped msg;

        // Prioridad simple: primero miro si ha llegado un comando, y
        // si no existe o ha caducado, compruebo un teleop

        if(comando_recibido)
        {
            rclcpp::Duration tiempo_comando = this->now() - comando.header.stamp;

            if(tiempo_comando < reciente) // comprobamos que no haya caducado el tiempo desde que llego el mensaje
            {
                msg = comando;
                msg.header.stamp = this->now();
                pub_coche_->publish(msg);
                return;
            }
        }
        
        if(teleop_recibido)
        {
            rclcpp::Duration tiempo_teleop = this->now() - teleop.header.stamp;

            if(tiempo_teleop < reciente)  // comprobamos que no haya caducado el tiempo desde que llego el mensaje
            {
                msg = teleop;
                msg.header.stamp = this->now();
                pub_coche_->publish(msg);
                return;
            }
        }

        publicarParada();

    }

    void callbackTeleopVel(const TwistStamped::SharedPtr msg)
    {
        teleop = *msg;
        teleop_recibido = true;
    }

    void callbackComandos(const TwistStamped::SharedPtr msg)
    {
        comando = *msg;
        comando_recibido = true;
    }

    void callbackEmergencia(const Bool::SharedPtr msg)
    {
        emergencia = msg->data;
        
        if(emergencia)
        {
            publicarParada();
        }
        RCLCPP_WARN(this->get_logger(), "Boton de emergencia pulsado!!!");
    }

    rclcpp::Subscription<TwistStamped>::SharedPtr sub_teleop_vel_;
    rclcpp::Subscription<TwistStamped>::SharedPtr sub_comandos_;
    rclcpp::Subscription<Bool>::SharedPtr sub_boton_emergencia_;

    rclcpp::Publisher<TwistStamped>::SharedPtr pub_coche_;

    rclcpp::TimerBase::SharedPtr prioridad_timer_;
    rclcpp::TimerBase::SharedPtr client_timer_;

    rclcpp::Client<Permiso>::SharedPtr client_;

    double timer_client_;
    double timer_;

    bool emergencia;
    bool hayPermiso;
    
    TwistStamped teleop;
    TwistStamped comando;

    bool teleop_recibido;
    bool comando_recibido;
};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<NodoCentral>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}