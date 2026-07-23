#include <stdio.h>
#include <netinet/in.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
#include <stdbool.h>

int handle_client(int client_socket){
    char buf[1024];

    ssize_t n = read(client_socket, buf, sizeof(buf) - 1);
    if(n <= 0){
        perror("read");
        close(client_socket);
        return -1;
    }

    buf[n] = '\0';
    printf("REQUEST:\n%s\n", buf);

    const char *body = "Hello, World!\n";
    char response[256];

    int len = snprintf(response, sizeof(response),
    "HTTP/1.1 200 PK\r\n"
    "Content_Type: text/plain; charset=utf-8\r\n"
    "Content-Length: %zu\r\n"
    "Connection: close\r\n"
    "\r\n"
    "%s",
    strlen(body), body);

    write(client_socket, response, len);

    shutdown(client_socket, SHUT_WR);
    close(client_socket);
    return 0;
}

int main(void) {
    /* declare */
    int rc = 0;
    struct sockaddr_in bind_addr;
    int tcp_socket = 0;
    int ret = 0;
    int client_socket = 0;
    int enabled = true;

    setbuf(stdout, NULL);   // disable stdout buffering

    /* initialize */
    memset(&bind_addr, 0, sizeof(bind_addr));
    tcp_socket = socket(
    AF_INET, /* IPv4 */
    SOCK_STREAM, /* TCP */
    0);

    if (tcp_socket < 0){
        perror("socket()");
        return 1;
    }

    printf("socket creation successful\n");

    (void)setsockopt(tcp_socket, SOL_SOCKET, SO_REUSEADDR, &enabled, sizeof(enabled));


    bind_addr.sin_port = htons(6767);
    bind_addr.sin_family = AF_INET;
    bind_addr.sin_addr.s_addr = INADDR_ANY;

   

    rc = bind(tcp_socket, (const struct sockaddr*)&bind_addr, sizeof(bind_addr));
    if(rc < 0){
        perror("bind()");
        ret = 1;
        return 1;
    }
    printf("bind successful\n");

    rc = listen(tcp_socket, SOMAXCONN);
    if(rc < 0){
        perror("listen()");
        ret = 1;
        goto exit;
    }
    printf("listen successful\n");
    fflush(stdout);

    for(;;){
        printf("waiting for connections ... \n");
        fflush(stdout);

        client_socket = accept(tcp_socket, NULL, NULL);

        if (client_socket < 0) {
            perror("accept()");
            continue;
        }

        printf("got a connection\n");
        rc = handle_client(client_socket);
    }
    

    exit:
     close(tcp_socket);

     return ret;
}