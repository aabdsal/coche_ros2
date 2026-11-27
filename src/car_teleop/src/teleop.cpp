#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist_stamped.hpp"
#include <chrono>
#include <functional>
#include <memory>
#include <termios.h>
#include <string>
#include <unistd.h>

using TwistStamped = geometry_msgs::msg::TwistStamped;

class TerminalRawMode 
{
public:
  TerminalRawMode() : active_(false) 
  {
    if (isatty(STDIN_FILENO)) 
    {
      if (tcgetattr(STDIN_FILENO, &orig_) == 0) 
      {
        termios raw = orig_;
        // Desactiva modo canónico (línea con Enter) y eco en pantalla
        raw.c_lflag &= static_cast<tcflag_t>(~(ICANON | ECHO));
        // Lectura no bloqueante con espera máxima de 0.1s (1 * 100ms)
        raw.c_cc[VMIN] = 0;
        raw.c_cc[VTIME] = 1;

        if (tcsetattr(STDIN_FILENO, TCSANOW, &raw) == 0) 
        {
          active_ = true;
        }
      }
    }
  }

  ~TerminalRawMode() 
  {
    restore();
  }

  void restore() 
  {
    if (active_) 
    {
      tcsetattr(STDIN_FILENO, TCSANOW, &orig_);
      active_ = false;
    }
  }

private:
  termios orig_{};
  bool active_;
};

class TeleopCar : public rclcpp::Node 
{
public:
    TeleopCar() : Node("teleop_ali") 
    {
        timer_ = 0.1; // 10 Hz
        vel_lineal_ = 0.0;
        vel_angular_ = 0.0;

        info_terminal = R"(
        Teleop Terminal Ali
        ----------------
        Commandos:
        w - Delante
        s - Detrás
        a - Girar izquierda hacia delante
        d - Girar derecha hacia delante
        z - Girar izquierda hacia detras
        c - Girar derecha hacia detras
        espacio - Parar
        q - salir del teleop
        )";

        car_pub_ = 
        this-> create_publisher<TwistStamped>("/teleop_vel", 10);

        teleop_timer_ = this->create_wall_timer(std::chrono::duration<double>(timer_), std::bind(&TeleopCar::move, this));
        RCLCPP_INFO(this->get_logger(), "TeleopCar has been started.");
        RCLCPP_INFO(this->get_logger(), "%s", info_terminal.c_str());
    }

    void setVLineal(double vel_lineal)
    {
        this->vel_lineal_ = vel_lineal;
    }

    void setVAngular(double vel_angular)
    {
        this->vel_angular_ = vel_angular;
    }

private:

    void move()
    {
        TwistStamped twist;
        twist.header.stamp = this->get_clock()->now();

        twist.twist.linear.x = vel_lineal_;
        twist.twist.angular.z = vel_angular_;

        car_pub_->publish(twist);
    }

    rclcpp::Publisher<TwistStamped>::SharedPtr car_pub_;
    rclcpp::TimerBase::SharedPtr teleop_timer_;

    double vel_lineal_;
    double vel_angular_;
    double timer_;

    std::string info_terminal;
};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    auto node = std::make_shared<TeleopCar>(); 
    
    
    TerminalRawMode term;
    char c = 0;
    while (c != 'q' && rclcpp::ok()) 
    {
        rclcpp::spin_some(node);
        
        ssize_t n = read(STDIN_FILENO, &c, 1);
        if (n > 0) 
        {
            switch (c)
            {
                case 'q':
                    break;
                case 'w': // Delante
                    node->setVLineal(0.2);
                    node->setVAngular(0.0);
                    break;
                case 'a': // Izquierda delante
                    node->setVLineal(0.2);
                    node->setVAngular(-0.2);
                    break;
                case 's': // Detras
                    node->setVLineal(-0.2);
                    node->setVAngular(0.0);
                    break;
                case 'd': // Derecha delante
                    node->setVLineal(0.2);
                    node->setVAngular(0.2);
                    break;
                case 'z': // Izquierda detras
                    node->setVLineal(-0.2);
                    node->setVAngular(0.2);
                    break;
                case 'c': // Derecha detras
                    node->setVLineal(-0.2);
                    node->setVAngular(-0.2);
                    break;
                case ' ':
                    node->setVLineal(0.0);
                    node->setVAngular(0.0);
                    break;
                default:
                break;
            }
        }
    }

    rclcpp::shutdown();
    
    return 0;
}
