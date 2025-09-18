#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#define N 64
//实现一个文件复制
int main(int argc, char *argv[])//第一个参数是参数个数，第二个参数是一个字符串数组，其中
//argv[0]是程序名，argv[1]是源程序的名称，argv[2]是目标文件的名称
{
    int fds, fdt ,n;//fds是源文件的描述符，fdt是目标文件的描述符，n是每次读到的字节数
    char buf[N];    //buf是读写的缓冲区

    if (argc< 3)
    {
        printf("Usge:%s <src_file> <dst_files>\n", argv[0]);
        return -1;
    }

    if((fds = open(argv[1],O_RDONLY)) < 0)
    {
        perror("fail to open src_file");
        return -1;
    }
    if((fdt = open(argv[2],O_WRONLY|O_CREAT|O_TRUNC,0666)) < 0)
    {
        perror("fail to open dst_file");
        return -1;
    }
    while((n = read(fds,buf,N)) > 0)// 从源文件中读取数据，每次读取N个字节，返回实际读取的字节数，
    {//如果返回值为0表示读到文件末尾，如果返回值为-1表示读取失败
        if(write(fdt,buf,n) < 0)//将读取到的数据写入目标文件中，写入n个字节
        {
            perror("fail to write");
            return -1;
        }
    }
}