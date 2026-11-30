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

void TaskQueue::dispatchTask(){
    // will take in a consumer as an argument and task-queue-inflight will have a pair of task and consumer ID 
    // will use mutex here for queue so no two consumer get the same task
    Task task = task_queue_ready.front();
    task_queue_ready.pop();
    task_queue_in_flight.push(task);
}

