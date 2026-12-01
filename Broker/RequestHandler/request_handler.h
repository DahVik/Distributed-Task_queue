#pragma once
#include "../TaskQueue/task_queue.h"

class Request_Handler{
    private:
        int s_sockfd;
        int port;
    public:
        Request_Handler(int port);
        ~Request_Handler();
        void start_accepting(TaskQueue& taskQueue);
        void add_queue();
        void stop();
};