#pragma once
#include "../Task/task.h"
#include <queue>

class TaskQueue{
    private:
        std::queue<Task> task_queue_ready;
        std::queue<Task> task_queue_in_flight;

    public:
        TaskQueue();
        ~TaskQueue();
        void addTask(Task task);
        void dispatchTask();

};