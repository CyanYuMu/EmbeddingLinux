#include <stdio.h>
#include <dirent.h>

int main(int argc,char *argv[])
{
    DIR* dirp; //
    struct dirent *dp; //定义一个指向目录项的指针,
    if(argc < 2)
    {
        printf("Usage:%s <dirname>\n",argv[0]);
        return -1;
    }
    if((dirp = opendir(argv[1])) == NULL)
    {
        perror("fail to open dir");
        return -1;
    }
    while ((dp = readdir(dirp)) != NULL)
    {
        printf("%s\n",dp->d_name);
    }
    closedir(dirp);
}