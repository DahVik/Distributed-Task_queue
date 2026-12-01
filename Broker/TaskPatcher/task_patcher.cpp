#include "task_patcher.h"
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

TaskPatcher::TaskPatcher(int port) : s_sockfd(-1), port(port) {};

TaskPatcher::~TaskPatcher(){
    closeConnection();
}

void TaskPatcher::connectWithConsumer(){
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(port);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    if(bind(sockfd, (struct sockaddr*) &serverAddr, sizeof(serverAddr)) < 0){
        std::cout<<"Binding with Consumer failed"<<std::endl;
        return;
    }

    if(listen(sockfd,100) < 0){
        std::cout<<"Listing failed with consumer"<<std::endl;
        return;
    }
    
    sockaddr_in clientAddr{};
    socklen_t client_len = sizeof(clientAddr);
    s_sockfd = accept(sockfd, (struct sockaddr*) &clientAddr, &client_len);
    std::cout<<"Consumer connected"<<std::endl;
}

void TaskPatcher::handleTasks(TaskQueue& taskQueue){
    while(true){
        std::optional<Task> task_opt = taskQueue.dispatchTask();
        if (!task_opt.has_value()) {
            continue;
        }
        char* msg = "Task received";
        if(send(s_sockfd, msg, strlen(msg),0) < 0){
            std::cout<<"Unable to send task"<<std::endl;
            return;
        }
        // task.state = TaskState::IN_FLIGHT;
        char buffer[1024] = {};
        if(recv(s_sockfd,buffer,sizeof(buffer),0) < 0){
            std::cout<<"Unable to receive data"<<std::endl;
        }
        // task.state = TaskState::ACK;
        std::cout<<"Task completed"<<std::endl;
    }
}


void TaskPatcher::closeConnection(){
    close(s_sockfd);
}