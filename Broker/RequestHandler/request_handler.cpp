#include "request_handler.h"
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

void Request_Handler::start_accepting(){
    s_sockfd = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if(bind(s_sockfd, (struct sockaddr*) &server_addr, sizeof(server_addr)) < 0){
        std::cout<<"Not able to bind"<<std::endl;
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

            std::cout<<"Message from client: "<<buffer<<std::endl;

            const char* msg = "Task received";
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
