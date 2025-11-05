/**
 * 之所以继承比直接实例化Node更被推荐，是因为继承方式可以在一个进程内组织多个节点，
 * 这对于提高节点间的通信效率是很有帮助的，但是直接实例化则与该功能不兼容。
 */
// 引入头文件
 #include "rclcpp/rclcpp.hpp"

// 自定义类继承 rclcpp::Node
class MyNode: public rclcpp::Node{
public:
    MyNode():Node("hello_node"){
        RCLCPP_INFO(this->get_logger(),"hello world!");
    }

};

int main(int argc, char *argv[])
{
    // 初始化：创建 Context 对象
    rclcpp::init(argc,argv);

    // 实例化
    auto node = std::make_shared<MyNode>();
    
    // 资源释放：销毁 Context 对象
    rclcpp::shutdown();
    return 0;
}