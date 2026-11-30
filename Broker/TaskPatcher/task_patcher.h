#pragma once
#include "../TaskQueue/task_queue.h"

class TaskPatcher{
    private:
        int s_sockfd;
        int port;
        TaskQueue task_queue;
    
    public:
        TaskPatcher(int port);
        ~TaskPatcher();
        void connectWithConsumer();
        void handleTasks();
        void closeConnection();
};