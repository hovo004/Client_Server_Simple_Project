#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>
#include <poll.h>
#include <signal.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdbool.h>
#include <string.h>

#define BUF_SIZE 1024
#define PORT 8080
#define MAX_CLIENTS 10
#define MAX_NAME_LEN 30
#define IP_ADDR "127.0.0.1" 
#define CONNECT_MSG "C"
#define SEND_OK "Y"
#define SEND_FAIL "N"
#define SEND_BROD "B"
#define EXIT_MSG "E"

typedef struct sockaddr sockaddr;
typedef struct sockaddr_in sockaddr_in;
typedef struct pollfd pollfd;

typedef struct Client_Info
{
    char name[MAX_NAME_LEN];
    pollfd p_fd;
} Client_Info;


void errExit(const char*);
void Fgets(char*);
void handler_SIGPIPE(int signum);
bool connect_to_server(sockaddr_in *client_addr);
bool send_name(char* msg);
void send_dst_and_msg();

Client_Info client;
int s_fd;
int flag = false;

int main()
{
    system ("clear");
    signal(SIGPIPE, handler_SIGPIPE);

    sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);

    client_addr.sin_family = AF_INET;
    client_addr.sin_port = htons(PORT);
    int x = inet_pton(AF_INET, IP_ADDR, &client_addr.sin_addr);
    if(x == -1)
        errExit("inet_pton failed");
    else if(x == 0)
        errExit("inet_pton bad address");

    if(connect_to_server(&client_addr))
        while(true)
        {
            send_dst_and_msg();
            if(flag)
            {
                printf("The server is Disconnected!\n");
                close(s_fd);
                return 1;
            }
        }
    else
    {
        return 1;
    }
    
    return 0;
}

void errExit(const char *msg)
{
    perror(msg);
    exit(EXIT_FAILURE);
}

void handler_SIGPIPE(int signum)
{
    flag = true;
}

void Fgets(char* message)
{
    while(getchar() != '\n');
    fgets(message, BUF_SIZE, stdin);
    int len = strlen(message);
    if(message != NULL && len > 0)
        message[len - 1] = '\0';
}

bool connect_to_server(sockaddr_in *client_addr)
{ 
    char msg[BUF_SIZE] = "";
    s_fd = socket(AF_INET, SOCK_STREAM, 0);
    if(s_fd == -1)
    {
        perror("socket failed: ");
        return false;
    }

    if(connect(s_fd, (sockaddr*)client_addr, sizeof(*client_addr)) == -1)
    {
        perror("connect failed: ");
        return false;
    }

    printf("Connected to Server :)\n");

    client.p_fd.fd = s_fd;
    client.p_fd.events = POLLIN;
    client.p_fd.revents = 0;

    printf ("Please wait...\n");
    sleep (2);
    int res = poll(&client.p_fd, 1, -1);

    if(res == -1)
    {
        perror("poll failed: ");
        return false;
    }
    else
    { 
        if(send_name(msg))
            return true;
        else
        {
            perror("send function call failed: ");
            return false;    
        }
    }
}   

bool send_name(char* msg)
{
    int rd = recv(s_fd, msg, BUF_SIZE, 0);
    if(rd == -1)
    {
        perror("recv failed");
    }
    else if(rd == 1)
    {
        if(!strcmp(msg, CONNECT_MSG))
        {
            printf("Please enter Your Name for Registration: ");
            scanf("%s", client.name);
            if(send(s_fd, client.name, strlen(client.name), 0) == -1)
            {
                perror("send Name failed:");
                return false;
            }
            memset(msg, 0, BUF_SIZE);
            rd = recv(s_fd, msg, BUF_SIZE, 0);
            if(rd == 1)
            {
                if(!strcmp(msg, SEND_OK))
                {
                    return true;
                }
                else if(!strcmp(msg, SEND_FAIL))
                {
                    printf("The Name not sended\n");
                    return false;
                }
            }
            else   
            {
                return false; 
            }
        }
    }
    else
    {
        printf("Mi ban en chgnac :(\n");
    }
}

void send_dst_and_msg()
{
    int input = 0;
    char msg [BUF_SIZE] = "";
    client.p_fd.events = POLLIN;
    client.p_fd.fd = s_fd;
    client.p_fd.revents = 0;

    printf ("Input (0) For Direct\n");
    printf ("      (1) For Write\n");
    printf ("      (2) For exit (Disconnect)\n");

    while(!scanf("%d", &input) || input < 0 || input > 2)
    {
        printf("Invalid input\n");
        while(getchar() != '\n') {continue;}
    }
    int res = poll(&client.p_fd, 1, 1000);
    if(res == -1)
    {
        perror("poll failed");
        return ;
    }else 
    {
        if(input == 0)
        {
            if(!(client.p_fd.revents & POLLIN))
            {
                printf("Direct empty:\n");
            }else
            {
                if( recv(s_fd, msg, BUF_SIZE, 0) == -1)
                {
                    perror("recv failed");
                    return;
                }
                printf ("\n");
                printf("  %s\n", msg);
                printf ("\n");
            }
        }
        else if (input == 1)
        {
            memset(msg, 0, BUF_SIZE);
            printf("Input Dst Name: ");
            scanf("%s", msg);

            if (strcmp (msg, "exit") == 0) { exit (0); }

            if(send(s_fd, msg, strlen(msg), 0) == -1)
            {
               perror("send failed");
               return;
            }
            memset(msg, 0, BUF_SIZE);    
            printf("Input message: ");
            getchar();
            fgets(msg, BUF_SIZE, stdin);
            
            if(send(s_fd, msg, strlen (msg) - 1, 0) == -1)
            {
               perror("send failed");
               return;
            }
            printf("sended\n");
        }
        else if (input == 2)
        {
            printf ("Disconnected\n");
            exit (0);
        }
    }
}