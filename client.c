#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>

#define N 32
#define R 1//user -register
#define L 2 //user-login
#define Q 3 //user - querry
#define H 4 //user -history

typedef struct{
    int type;
    char name[N];
    char data[256];
}MSG;

void do_register(int sockfd,MSG *msg)
{
    msg->type = R;
    printf("input name:");  
    scanf("%s",msg->name);
    getchar();
    printf("input passwd:");
    scanf("%s",msg->data);
    getchar();
    if(send(sockfd,msg,sizeof(MSG),0) < 0)
    {
        perror("fail to send");
        return -1;
    }
    if(recv(sockfd,msg,sizeof(MSG),0) < 0)
    {
        perror("fail to recv");
        return -1;
    }
    printf("%s\n",msg->data);
    return 0;
}

int do_login(int sockfd,MSG *msg)
{
    msg->type = L;
    printf("input name:");
    scanf("%s",msg->name);
    getchar();
    printf("input passwd:");
    scanf("%s",msg->data);
    getchar();
    if(send(sockfd,msg,sizeof(MSG),0) < 0)
    {
        perror("fail to send");
        return -1;
    }

    if(recv(sockfd,msg,sizeof(MSG),0) < 0)
    {
        perror("fail to recv");
        return -1;
    }

    if(strncmp(msg->data,"ok",2) != 0)
    {
        printf("%s\n",msg->data);
        return 0;
    }
    else
    {
        printf("login success\n");
    }

    return 1;
}

int do_querry(int sockfd,MSG *msg)
{
    printf("login ...\n");
}

int do_history(int sockfd,MSG *msghdr)
{
    printf("login ...\n");
    return 0;
}

// ./server 192.168.XXX.XX
int main(int argc, char const *argv[])
{
    int sockfd;
    struct sockaddr_in serveraddr;
    int n;
    MSG msg;

    if(argc!=3)
    {
        printf("Usge:%s serverip port.\n",argv[0]);
        return -1;
    }
    //create socket
    if((sockfd = socket(AF_INET,SOCK_STREAM,0)) < 0)
    {
        perror("fail to socket\n");
        return -1;
    }

    //对服务器进行一下清空
    bzero(&serveraddr,sizeof(serveraddr));//清空结构体
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_addr.s_addr = inet_addr(argv[1]);
    serveraddr.sin_port = htons(atoi(argv[2]));

    if(connect(sockfd,(struct sockaddr *)&serveraddr,sizeof(serveraddr))< 0 )
    {
        perror("fail to connect");
        return -1;
    }
    while(1)
    {
        printf("****************************************\n");
        printf("1.register            2.login            3.quit\n");
        printf("*****************************************");
        scanf("%d",&n);
        getchar();
        switch(n)
        {
            case 1:
                do_register(sockfd,&msg);
                break;
            case 2:
            if(do_login(sockfd,&msg) == 1)
            {
                goto next;
            }
                //do_login();
                break;
            case 3:
                close(sockfd);
                exit(0);
                break;
            default:
                printf("invalid data cmd.\n");
        }
    }

    next:
        while(1)
        {
            printf("***********************************");
            printf("*1.query_word  2.history_record   3.quit    \n");
            printf("**************************");
            scanf("%d",&n);
            getchar();
            switch(n)
            {
                case 1:
                do_querry(sockfd,&msg);
                break;
                case 2:
                do_history(sockfd,&msg);
                break;
                case 3:
                close(sockfd);
                exit(0);
                break;
                default:
                printf("invalid data cmd\n");
            }
        }
    return 0;
}
