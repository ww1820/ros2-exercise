/*  
  需求：编写服务端，接收客户端发送请求，提取其中两个整型数据，相加后将结果响应回客户端。
  步骤：
    1.包含头文件；
    2.初始化 ROS2 客户端；
    3.定义节点类；
      3-1.创建服务端；
      3-2.处理请求数据并响应结果。
    4.调用spin函数，并传入节点对象指针；
    5.释放资源。
*/

// 1.包含头文件；
#include "rclcpp/rclcpp.hpp"
#include "base_interfaces_demo/srv/echo.hpp"


using base_interfaces_demo::srv::Echo;

using std::placeholders::_1;
using std::placeholders::_2;

// 3.定义节点类；
class EchoService: public rclcpp::Node{
  public:
    EchoService():Node("empty_service"){
      // 3-1.创建服务端；
      server = this->create_service<Echo>("add_ints",std::bind(&EchoService::echo_callbackconst, this, _1, _2));
      RCLCPP_INFO(this->get_logger(),"add_ints 服务端启动完毕，等待请求提交...");
    }
  private:
    rclcpp::Service<Echo>::SharedPtr server;
    // 3-2.处理请求数据并响应结果。
    void echo_callbackconst(Echo::Request::SharedPtr req,const Echo::Response::SharedPtr res){
      res->output = req->input;
      RCLCPP_INFO(this->get_logger(),"请求数据:(%d),响应结果:%d", req->input, res->output);
    }
};

int main(int argc, char const *argv[])
{
  // 2.初始化 ROS2 客户端；
  rclcpp::init(argc,argv);

  // 4.调用spin函数，并传入节点对象指针；
  auto server = std::make_shared<EchoService>();
  rclcpp::spin(server);

  // 5.释放资源。
  rclcpp::shutdown();
  return 0;
}