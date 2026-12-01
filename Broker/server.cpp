#include <iostream>
#include "./RequestHandler/request_handler.h"
#include "TaskQueue/task_queue.h"
#include "TaskPatcher/task_patcher.h"
#include <thread>
using namespace std;

int main(){
    int port = 3940;
    Request_Handler request_handler(port);
    TaskPatcher taskPatcher(5000);
    TaskQueue taskQueue;
    std::thread producer_thread(&Request_Handler::start_accepting, &request_handler, std::ref(taskQueue));
    std::thread consumer_thread([&]() {
        taskPatcher.connectWithConsumer();
        taskPatcher.handleTasks(taskQueue);
    });

    producer_thread.join();
    consumer_thread.join();
}