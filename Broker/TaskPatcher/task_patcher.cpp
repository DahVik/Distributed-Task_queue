#include "task_patcher.h"
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

TaskPatcher::TaskPatcher(int port) : s_sockfd(-1), port(port), task_queue() {};

TaskPatcher::~TaskPatcher(){
    closeConnection();
}

void TaskPatcher::connectWithConsumer(){
    
}

void TaskPatcher::handleTasks(){

}

void TaskPatcher::closeConnection(){
    close(s_sockfd);
}