#include "task_queue.h"
#include <iostream>

TaskQueue::TaskQueue(){
    task_queue_ready = {};
    task_queue_in_flight = {};
}

TaskQueue::~TaskQueue(){
    if(task_queue_ready.size() != 0){
        std::cout<<"Some tasks are not done!!\n";
    }
    task_queue_ready = {};
    task_queue_in_flight = {};
}

void TaskQueue::addTask(Task task){
    task_queue_ready.push(task);
}

std::optional<Task> TaskQueue::dispatchTask() {
    if (task_queue_ready.empty()) {
        return std::nullopt;
    }
    Task task = task_queue_ready.front();
    task_queue_ready.pop();
    task.state = TaskState::IN_FLIGHT;
    task_queue_in_flight.push(task);
    return task;
}

