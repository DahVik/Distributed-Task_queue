#pragma once
#include <iostream>
#include <string>

enum class TaskState{
    READY,
    IN_FLIGHT,
    ACK
};

struct Task{
    int taskId;
    int producerId;
    TaskState state;
    std::string payload;
};