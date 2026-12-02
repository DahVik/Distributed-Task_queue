#include <iostream>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#include <string>
#include <cstring>

using namespace std;

int main(int argc, char* argv[]){
    if(argc != 3){
        cout<<"Please provide both producerID and password"<<endl;
        return 0;
    }

    int producerId = stoi(argv[1]);
    char* password = argv[2];
    // password checking function using b_crypt 

    int c_sockfd = socket(AF_INET, SOCK_STREAM, 0);
    int opt = 1;
    setsockopt(c_sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(3940);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if(connect(c_sockfd, (struct sockaddr*) & server_addr, sizeof(server_addr)) < 0){
        cout<<"Connection failed"<<endl;
        return 0;
    }

    string input;

    while(true){
        cout>>"Producer ";
        cin>>input;
        if(input == "exit"){
            cout<<"Exiting"<<endl;
            return 1;
        }
        input += '_';
        input += to_string(producerId);
        // input += '/n';
        const char* msg = input.c_str();

        int bytes_send = send(c_sockfd, msg, strlen(msg),0);
        if(bytes_send < 0){
            cout<<"Task not able to send"<<endl;
            break;
        }

        char buffer[1024] = {0};
        int bytes_received = recv(c_sockfd, buffer, sizeof(buffer), 0);
        if(bytes_received == 0){
            cout<<"Server disconnected."<<endl;
            break;
        }
        cout<<"Status of task: "<<buffer<<endl;
    }
    close(c_sockfd);
    cout<<"Connection closed."<<endl;
    return 0;
}