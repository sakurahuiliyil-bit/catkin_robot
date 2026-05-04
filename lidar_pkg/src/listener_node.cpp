#include "ros/ros.h"
#include "std_msgs/String.h"
#include <sstream>

// 回调函数订阅者接收到消息后，处理消息的逻辑代码
void Callback(const std_msgs::String msg)
{
    ROS_INFO("I heard: %s", msg.data.c_str());
}

int main(int argc, char **argv)
{
    // 指定结点名称， 初始化ros相关工具, 初始化ros结点
    ros::init(argc, argv, "listen_node");

    // 创建指向此进程节点的句柄。第一个创建的NodeHandle将实际执行节点的初始化。调用ros::start()，从而启动各个组件
    ros::NodeHandle n;

    // 订阅主节点的聊天主题。每当有新消息到达时，ROS 都会调用chatterCallback()函数。第二个参数是队列大小，以防我们无法足够快地处理消息
    ros::Subscriber lidar_sub=n.subscribe("lidar", 1000, Callback);

    // ros::spin()会进入一个循环，尽可能快地调用消息回调函数
    ros::spin();
    
    return 0;
}