#include "request_handler.h"
#include "../Task/task.h"
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#include <iostream>
#include <cstring>
#include <string>

Request_Handler::Request_Handler(int port): s_sockfd(-1), port(port) {};

Request_Handler::~Request_Handler(){
    stop();
}

void Request_Handler::start_accepting(TaskQueue& taskQueue){
    s_sockfd = socket(AF_INET, SOCK_STREAM, 0);
    int opt = 1;
    setsockopt(s_sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if(bind(s_sockfd, (struct sockaddr*) &server_addr, sizeof(server_addr)) < 0){
        std::cout<<"Not able to bind with producer"<<std::endl;
        return;
    }

    if(listen(s_sockfd,20) < 0){
        std::cout<<"Not able to listen"<<std::endl;
        return;
    }

    while(true){
        sockaddr_in client_addr{};
        socklen_t client_len = sizeof(client_addr);
        int new_fd = accept(s_sockfd, (struct sockaddr*)&client_addr, &client_len);

        while(true)
            {char buffer[1024] = {0};

            if(recv(new_fd, buffer, sizeof(buffer), 0) <= 0){
                std::cout<<"Connection closed"<<std::endl;
                stop();
                return;
            }
            std::string payload = "";
            std::string id = "";
            bool done = false;
            for(int i =0;i<sizeof(buffer);i++){
                if(buffer[i] == '_'){
                    done = true;
                    continue;
                }
                if(done) id += buffer[i];
                else payload += buffer[i];
            }
            int producerId = stoi(id);
            std::cout<<"Message from client: "<<producerId<<" "<<" recieved."<<std::endl;

            // int taskId = generateTaskId(); will create this function in Task Queue class 
            int taskId = 1;
            Task task = {taskId, producerId, TaskState::READY, payload};
            taskQueue.addTask(task);
            // store this taskId and producerId mapping somewhere 
            // std::string res = std::to_string(taskId);
            const char* msg = "Task added";
            if(send(new_fd, msg, strlen(msg), 0) < 0){
                std::cout<<"Message not sent"<<std::endl;
                return;   
            }
        }
        close(new_fd);
    }

}

void Request_Handler::stop(){
    close(s_sockfd);
}
