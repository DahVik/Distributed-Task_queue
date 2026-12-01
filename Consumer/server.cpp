#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#include <iostream>
#include <cstring>

int main(){
    int c_sockfd = socket(AF_INET, SOCK_STREAM, 0);
    int opt = 1;
    setsockopt(c_sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(5000);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    if(connect(c_sockfd, (struct sockaddr*) &serverAddr, sizeof(serverAddr)) < 0){
        std::cout<<"Error connecting with broker"<<std::endl;
        return 0;
    }

    
    while (true)
    {
        char buffer[1024] = {0};
        if(recv(c_sockfd,buffer,sizeof(buffer),0) < 0){
            std::cout<<"Error in fecthing task"<<std::endl;
            break;
        }

        std::cout<<"Task received"<<std::endl;

        char* msg = "Done task";
        if(send(c_sockfd,msg,strlen(msg),0) < 0){
            std::cout<<"Error in sending the message"<<std::endl;
            break;
        }
    }   

}