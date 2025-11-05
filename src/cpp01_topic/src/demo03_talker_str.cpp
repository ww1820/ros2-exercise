/*  
  需求：以某个固定频率发送文本“hello world!”，文本后缀编号，每发送一条消息，编号递增1。
  步骤：
    1.包含头文件；
    2.初始化 ROS2 客户端；
    3.定义节点类；
      3-1.创建发布方；
      3-2.创建定时器；
      3-3.组织消息并发布。
    4.调用spin函数，并传入节点对象指针；
    5.释放资源。
*/

// 1.包含头文件；
#include "rclcpp/rclcpp.hpp"
#include "base_interfaces_demo/msg/test.hpp"

using base_interfaces_demo::msg::Test;

using namespace std::chrono_literals;

// 3.定义节点类；
class MinimalPublisher : public rclcpp::Node
{
  public:
    MinimalPublisher()
    : Node("minimal_publisher"), count_(0)
    {
      // 3-1.创建发布方；
      publisher_ = this->create_publisher<Test>("topic", 10);
      // 3-2.创建定时器；
      timer_ = this->create_wall_timer(1s, std::bind(&MinimalPublisher::timer_callback, this));
    }

  private:
    void timer_callback()
    {
      // 3-3.组织消息并发布。
      auto message = Test();

      message.header.stamp = this->get_clock()->now();  // 当前时间
      message.header.frame_id = "base_link";  // 坐标系

      message.num = count_++;
      RCLCPP_INFO(this->get_logger(), "发布的消息：'%d'", message.num);
      publisher_->publish(message);
  
    }
    rclcpp::TimerBase::SharedPtr timer_;
    rclcpp::Publisher<Test>::SharedPtr publisher_;
    int32_t count_;
};

int main(int argc, char * argv[])
{
  // 2.初始化 ROS2 客户端；
  rclcpp::init(argc, argv);
  // 4.调用spin函数，并传入节点对象指针。
  rclcpp::spin(std::make_shared<MinimalPublisher>());
  // 5.释放资源；
  rclcpp::shutdown();
  return 0;
}