#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist_stamped.hpp"
#include "std_msgs/msg/string.hpp"

using namespace std;
using TwistStamped = geometry_msgs::msg::TwistStamped;
using String = std_msgs::msg::String;

class NodoComandos : public rclcpp::Node 
{
public:
    NodoComandos() : Node("nodo_comandos") 
    {
        pub_ = this->create_publisher<TwistStamped>("comandos_vel", 10);
        sub_ = this->create_subscription<String>("comandos_text", 10, std::bind(&NodoComandos::comando, this, std::placeholders::_1));
    
        RCLCPP_INFO(this->get_logger(), "NodoComandos has been started.");
    }

private:
    void comando(const String::SharedPtr comando)
    {
        TwistStamped msg;   
        if(comando->data == "adelante")
        {
            msg.twist.linear.x = 1.0;
            msg.twist.angular.z = 0.0;
        }
        else if(comando->data == "atras")
        {
            msg.twist.linear.x = -1.0;
            msg.twist.angular.z = 0.0;
        }
        else if(comando->data == "derecha")
        {
            msg.twist.linear.x = 0.0;
            msg.twist.angular.z = 0.2;
        }
        else if(comando->data == "izquierda")
        {
            msg.twist.linear.x = 0.0;
            msg.twist.angular.z = -0.2;
        }
        else
        {
            msg.twist.linear.x = 0.0;
            msg.twist.angular.z = 0.0;
        }
        msg.header.stamp = this->now();
        pub_->publish(msg);
    }

    rclcpp::Publisher<TwistStamped>::SharedPtr pub_;
    rclcpp::Subscription<String>::SharedPtr sub_;
};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<NodoComandos>(); 
    rclcpp::spin(node);    
    rclcpp::shutdown();
    return 0;
}
