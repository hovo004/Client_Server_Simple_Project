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
#include <stdbool.h>
#include <errno.h>

#define BUF_SIZE 1024
#define PORT 8080
#define MAX_CLIENTS 10
#define MAX_NAME_LEN 30
#define CONNECT_MSG "C"
#define CONNECT_FAIL "D"
#define SEND_OK "Y"
#define SEND_FAIL "N"
#define SEND_BROD "B"
#define EXIT_MSG "E"
#define BROADCAST_MSG "\n::: For All Accounts From: "
#define NORM_MSG "\n>>> Message From: "

typedef struct sockaddr sockaddr;
typedef struct sockaddr_in sockaddr_in;
typedef struct pollfd pollfd;

typedef struct Client_Info
{
    char name[MAX_NAME_LEN];
    pollfd p_fd;
} Client_Info;
Client_Info clients[MAX_CLIENTS] = {0};

void errExit(const char *msg);
void disconnect(Client_Info *client, const char *msg);
bool Accept(sockaddr_in *peer_addr);
void recv_and_send();
int find_acc_index (const char* name, size_t name_sz);

int s_fd;
void handler_SIGPIPE(int signum);
int free_index = 0;
bool flag = false;

int main()
{
    sockaddr_in server_addr;
    socklen_t server_len = sizeof(server_addr);
    sockaddr_in peer_addr;
    socklen_t peer_len = sizeof(peer_addr);
    pollfd peers;

    for(int i = 0; i < MAX_CLIENTS; i++)   // -1 is empty
    {
        clients[i].p_fd.fd = -1;             
    }
    
    s_fd = socket(AF_INET, SOCK_STREAM, 0);
    if(s_fd == -1) { errExit("server socket failed");}

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if(bind(s_fd, (sockaddr*)&server_addr, sizeof(server_addr)) == -1) {errExit("bind failed"); }    
    if(listen(s_fd, 10) == -1) {errExit("listen failed");}
    system ("clear");
    printf("Server listening on port %d\n", PORT);

    while(true)
    {
        Accept(&peer_addr);
        recv_and_send(&peers);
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

void disconnect(Client_Info *client, const char* msg)
{
    perror(msg);
    close(client->p_fd.fd);
    printf("The %s is Disconnected!\n\n", client->name);
    memset(client, 0, sizeof(Client_Info));
    client->p_fd.fd = -1;
}

bool Accept(sockaddr_in *peer_addr)
{
    free_index = 0;
    socklen_t peer_len = sizeof(*peer_addr);
    pollfd obj = {0};
    obj.fd = s_fd;
    obj.events |= POLLIN;
    
    int res = poll (&obj, 1, 3000);
    if (res < 0)
    {
        perror ("Server: Poll have some problem");
        return false;
    }
    else if (res == 0)
    {
        return true;
    }
    else 
    {        
        while (clients[free_index].p_fd.fd  != -1 && free_index < MAX_CLIENTS) { free_index++; }

        if(free_index >= MAX_CLIENTS)
        {
            return true;
        }
        clients[free_index].p_fd.fd = accept (s_fd, (sockaddr*)peer_addr, &peer_len);
        if(clients[free_index].p_fd.fd == -1)
        {
            perror ("Server: Accept Failed" );
            return false;
        }
        else
        {
            clients[free_index].p_fd.events |= POLLIN;
            if(send (clients[free_index].p_fd.fd, CONNECT_MSG, strlen(CONNECT_MSG), 0) <= 0)
            {
                disconnect(&clients[free_index], "send 3");
                return false;
            }
        }
    
        if(recv(clients[free_index].p_fd.fd, clients[free_index].name, sizeof(clients[free_index].name), 0) <= 0)
        {
            disconnect(&clients[free_index], "recv 1");
            return false;
        }  
        
        if(send(clients[free_index].p_fd.fd, SEND_OK, strlen(SEND_OK), 0) <= 0)
        {
            disconnect(&clients[free_index], "recv 2");
            return false;
        }

        char peer_ip[INET_ADDRSTRLEN];
        if(inet_ntop(AF_INET, &peer_addr->sin_addr, peer_ip, sizeof(peer_ip)) != NULL)
        {
            printf ("\n");
            printf("                    | NAME --> %s\n", clients[free_index].name);
            printf("Connected to server | \n" );
            printf("                    | IP   --> %s\n\n", peer_ip);
        }
        else
        {
            disconnect(&clients[free_index], "inet_ntop");
            return false;
        }
    }
    return true;        
}

void recv_and_send()
{
    pollfd arr[MAX_CLIENTS] = {0};

    for(int i = 0; i < MAX_CLIENTS; ++i)
    {
        memcpy(&arr[i], &clients[i].p_fd, sizeof(pollfd));
    }

    int ready_cli_count = poll (arr, MAX_CLIENTS, 5000);
    
    if (ready_cli_count < 0)
    {
        perror ("Server: Clients Poll is Failed");
        return;
    }
    else if (ready_cli_count > 0 && ready_cli_count <= MAX_CLIENTS)
    {
        for (int i = 0; ready_cli_count != 0; i++)
        {
            if (!(arr[i].revents & POLLIN))
            {
                continue;
            }
            else 
            {
                ready_cli_count--;
                char msg [BUF_SIZE] = {0};
                if(recv(clients[i].p_fd.fd, msg, BUF_SIZE, 0) <= 0)
                {
                    disconnect(&clients[i], "recv 3"); 
                    continue;
                }   
                
                // IS Exit Message (must be done)

            /*    if (strcmp (msg, "exit") == 0)
                {
                    close (clients [i].p_fd.fd);
                    printf ("The %s has disconnected\n", clients [i].name);
                    memset (&clients [i], 0, sizeof (Client_Info));
                    continue;
                } 
            */

                int cli_i = find_acc_index (msg, strlen(msg));
                memset (msg, 0, BUF_SIZE);

                if(recv(clients[i].p_fd.fd, msg, BUF_SIZE, 0) <= 0)
                {
                    disconnect(&clients[i], "recv 4");
                    return;
                }

                // send to history (must be done)

                char send_user [BUF_SIZE] = "";
                if (cli_i == -1) // broadcast
                {
                    strcpy (send_user, BROADCAST_MSG);
                    strcat (send_user, clients[i].name);
                    strcat (send_user, "\n");

                    for (size_t j = 0; j < MAX_CLIENTS; j++)
                    {
                        if (j == i) {continue;}

                        if (clients[j].p_fd.fd <= 0) {continue;}

                        if ((send (clients[j].p_fd.fd, send_user, strlen(send_user), MSG_MORE) <= 0) )
                        {
                            disconnect(&clients[j], "send 4");
                            continue;
                        }
                        if ((send (clients[j].p_fd.fd, msg, strlen(msg), 0) <= 0) )
                        {
                            disconnect(&clients[j], "send 5");
                        }
                    }
                }
                else
                {
                    strcpy (send_user, NORM_MSG);
                    strcat (send_user, clients[i].name);
                    strcat (send_user, "\n");

                    if ((send (clients[cli_i].p_fd.fd, send_user, strlen(send_user), 0) <= 0) )
                    {
                        disconnect(&clients[cli_i], "send 6");
                    }
                    if ((send (clients[cli_i].p_fd.fd, msg, strlen(msg), MSG_MORE) <= 0) )
                    {
                        disconnect(&clients[cli_i], "send 7");
                        continue;
                    }
                }
            }
        }  
    }
}
int find_acc_index(const char* name, size_t namesz)
{
    for(int i = 0; i < MAX_CLIENTS; i++)
    {
        if(!strcmp(name, clients[i].name))
            return i;
        
        continue;
    }
    return -1;
}