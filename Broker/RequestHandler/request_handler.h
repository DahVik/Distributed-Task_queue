#pragma once

class Request_Handler{
    private:
        int s_sockfd;
        int port;
    public:
        Request_Handler(int port);
        ~Request_Handler();
        void start_accepting();
        void add_queue();
        void stop();
};