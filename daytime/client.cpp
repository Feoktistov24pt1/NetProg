#include <iostream>
#include <cstring>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdexcept>

int main() {
    const char* server_ip = "172.16.40.1";
    const int port = 7; //13

    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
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

    const char msg[] = "GET TIME";
    ssize_t sent = sendto(sockfd, msg, strlen(msg), 0,
                          (struct sockaddr*)&server_addr, sizeof(server_addr));
    if (sent < 0) {
        close(sockfd);
        throw std::runtime_error("Failed to send message");
    }

    char buffer[256] = {0};
    socklen_t addr_len = sizeof(server_addr);
    ssize_t received = recvfrom(sockfd, buffer, sizeof(buffer) - 1, 0,
                                (struct sockaddr*)&server_addr, &addr_len);
    if (received < 0) {
        close(sockfd);
        throw std::runtime_error("Failed to receive response");
    }

    std::cout << "Daytime response: " << buffer << std::endl;
    close(sockfd);
    return 0;
}
