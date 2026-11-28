#include <iostream>
#include "./RequestHandler/request_handler.h"
using namespace std;

int main(){
    int port = 3940;
    Request_Handler request_handler(port);
    request_handler.start_accepting();
}