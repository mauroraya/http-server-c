#include <sys/socket.h>
#include <netinet/in.h>
#include <stdio.h>
#include <fcntl.h>
#include <string.h>
#include <sys/sendfile.h>
#include <unistd.h>

int main()
{
    int PORT = 8080;
    int MAX_CONNS = 10;

    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0)
    {
        perror("socket failed");
        return 1;
    }

    struct sockaddr_in addr = {
        .sin_family = AF_INET,
        .sin_port   = htons(PORT),
        .sin_addr   = INADDR_ANY
    };

    if (bind(server_fd, (struct sockaddr*)&addr, sizeof(addr)) < 0)
    {
        perror("bind failed");
        return 1;
    }

    if (listen(server_fd, MAX_CONNS) < 0)
    {
        perror("listen failed");
        return 1;
    }

    int client_fd = accept(server_fd, 0, 0);
    if (client_fd < 0)
    {
        perror("accept failed");
        return 1;
    }

    int size = 256;
    char buffer[256] = {0};
    if (recv(client_fd, buffer, size, 0) < 0)
    {
        perror("recv failed");
        return 1;
    }
    printf("%s", buffer);

    // wget localhost:8080/index.html

    // GET /index.html HTTP/1.1
    // Host: localhost
    // Accept-Encoding: gzip, deflate, br, zstd
    // Accept: */*
    // User-Agent: Wget/2.3.0
    // Connection: keep-alive

    char *file = buffer + 5;
    printf("%s", file);

    // index.html HTTP/1.1
    // Host: localhost
    // Accept-Encoding: gzip, deflate, br, zstd
    // Accept: */*
    // User-Agent: Wget/2.3.0
    // Connection: keep-alive

    *strchr(file, ' ') = '\0';
    printf("%s\n", file);

    // index.html

    int file_fd = open(file, 0, 0);
    if (file_fd < 0)
    {
        perror("open failed");
        return 1;
    }

    char *header =
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/html\r\n"
        "Connection: close\r\n\r\n";

    if (send(client_fd, header, strlen(header), 0) < 0)
    {
        perror("send failed");
        return 1;
    }

    if (sendfile(client_fd, file_fd, 0, 256) < 0)
    {
        perror("sendfile failed");
        return 1;
    }

    close(file_fd);
    close(client_fd);
    close(server_fd);

    return 0;
}
