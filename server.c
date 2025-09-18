#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <unistd.h>
#include <sqlite3.h>
#include <signal.h>
#include <fcntl.h>

#define DATABASE "my.db"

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

void do_register(int acceptfd,MSG *msg,sqlite3* db)
{
    char* errmsg;
    char sql[128];
    sprintf(sql,"insert into usr values('%s','%s');",msg->name,msg->data);
    printf("sql = %s\n",sql);
    if(sqlite3_exec(db,sql,NULL,NULL,&errmsg) != SQLITE_OK)
    {
        printf("failed to register:%s\n",errmsg);
        sqlite3_free(errmsg);
        strcpy(msg->data,"failed to register");
    }
    else
    {
        printf("register success\n");
        strcpy(msg->data,"register success");
    }
    if(send(acceptfd,msg,sizeof(MSG),0)<0)
    {
        perror("failed to send");
        return -1;
    }
}

int do_login(int acceptfd,MSG *msg,sqlite3* db)
{
    
    return 1;
}

int do_querry(int acceptfd,MSG *msg,sqlite3* db)
{
    printf("login ...\n");
}

int do_history(int acceptfd,MSG *msghdr,sqlite3* db)
{
    printf("login ...\n");
    return 0;
}

int do_client(int acceptfd,sqlite3 *db)
{
    MSG msg;
    while(recv(acceptfd,&msg,sizeof(MSG),0) > 0)
    {
        printf("type = %d\n",msg.type);
        switch(msg.type)
        {
            case R:
                do_register(acceptfd,&msg,db);
                break;
            case L:
                do_login(acceptfd,&msg,db);
                break;
            case Q:
                do_querry(acceptfd,&msg,db);
                break;
            case H:
                do_history(acceptfd,&msg,db);
                break;
            default:
                printf("error type\n");
                break;
        }
    }
    return 0;
}

// ./server 192.168.XXX.XX
int main(int argc, char const *argv[])
{
    int sockfd;
    struct sockaddr_in serveraddr;
    int n;
    MSG msg;
    sqlite3 *db;
    int acceptfd;
    pid_t pid;

    if(argc!=3)
    {
        printf("Usge:%s serverip port.\n",argv[0]);
        return -1;
    }

    //open database
    if(sqlite3_open(DATABASE,&db) != SQLITE_OK)
    {
        fprintf(stderr,"Can't open database: %s\n",sqlite3_errmsg(db));
        return -1;
    }
    else
    {
        fprintf(stderr,"Opened database successfully\n");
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

    if(bind(sockfd,(struct sockaddr*)&serveraddr,sizeof(serveraddr))<0)
    {
        perror("failed to bind");
        return -1;
    }

    if(listen(sockfd,5) < 0)
    {
        printf("failed to listen");
        return -1;
    }

    //处理僵尸进程
    signal(SIGCHLD,SIG_IGN);//忽略子进程退出信号

    while(1)
    {   
        if(acceptfd = accept(sockfd,NULL,NULL)<0)
        {
            perror("failed to accept");
            return -1;
        }
        if((pid = fork()) < 0)
        {
            perror("failed to fork");
            return -1;
        }
        else if(pid == 0)//处理对应客户端的具体消息,子进程所作的事情
        {//处理客户端具体信息
            close(sockfd);
            do_client(acceptfd,db);
            sqlite3_close(db);
            close(acceptfd);
            exit(0);
        }
        else//father用来接收客户端的一个请求
        {
            close(acceptfd);
        }
    }
      
    return 0;
}

//以只写方式打开文件1.txt。如果文件不存在则创建，如果文件存在则被清空
