#include <iostream>
#include <cstring>
#include <string>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdexcept>

int main() {
    const char* server_ip = "172.16.40.1";
    const int port = 7;

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        throw std::runtime_error("Failed to create socket");
    }

    struct sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    if (inet_pton(AF_INET, server_ip, &server_addr.sin_addr) <= 0) {
        close(sockfd);
        throw std::runtime_error("Invalid server address");
    }

    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        close(sockfd);
        throw std::runtime_error("Connection failed");
    }

    std::string message = "Hello from NetProg client!";
    if (send(sockfd, message.c_str(), message.size(), 0) < 0) {
        close(sockfd);
        throw std::runtime_error("Send failed");
    }

    char buffer[256] = {0};
    ssize_t received = recv(sockfd, buffer, sizeof(buffer) - 1, 0);
    if (received < 0) {
        close(sockfd);
        throw std::runtime_error("Receive failed");
    }

    std::cout << "Echo response: " << std::string(buffer, received) << std::endl;
    close(sockfd);
    return 0;
}
