#include "ros/ros.h"
#include "std_msgs/String.h"
#include <sstream>

int main(int argc, char **argv)
{
    // 指定结点名称， 初始化ros相关工具
    ros::init(argc, argv, "talk_node");

    // 创建指向此进程节点的句柄。第一个创建的NodeHandle将实际执行节点的初始化。调用ros::start()，从而启动各个组件
    ros::NodeHandle n;

    // 通知主节点我们将在chatter主题上发布一条std_msgs/String类型的消息
    ros::Publisher lidar_pub = n.advertise<std_msgs::String>("lidar", 1000);

    // 发布话题的频率
    ros::Rate loop_rate(10);

    // 循环向发布的话题发送消息
    int count = 0;
    while (ros::ok())
    {
        // 制作消息
        std_msgs::String msg;
        std::stringstream ss;
        ss << "hello world" << count;
        msg.data = ss.str();

        // 向话题发布消息
        lidar_pub.publish(msg);

        // 我们实际上是将消息广播给所有联网的人
        ROS_INFO("%s", msg.data.c_str());

        // 如果这个应用程序中添加了一个订阅，这里需要调用ros::spinOnce()
        ros::spinOnce();

        // 现在我们使用ros::Rate对象来休眠剩余时间，以便达到 10Hz 的发布速率
        loop_rate.sleep();

        count++;
    }

    return 0;
}