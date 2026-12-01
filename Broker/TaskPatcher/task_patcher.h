#pragma once
#include "../TaskQueue/task_queue.h"
#include "../Task/task.h"
#include <iostream>
#include <cstring>
#include <optional>

class TaskPatcher{
    private:
        int s_sockfd;
        int port;
    
    public:
        TaskPatcher(int port);
        ~TaskPatcher();
        void connectWithConsumer();
        void handleTasks(TaskQueue& taskQueue);
        void closeConnection();
};