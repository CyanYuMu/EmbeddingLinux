#include <stdio.h>

#define N 128

typedef struct Student
{
    int num;
    char name[20];
    int age;
    char addr[30];
}STU;



int main(int argc,char *argv[]) 
{
    FILE *fpd, *fps;
    FILE *fp;
    int ch;
    int n;
    STU stu[2] = {1,{2,"lisi",20,"beijing"},{3,"wangwu",22,"shanghai"}};
    if(fread(stu,sizeof(STU),10,fp) != 2)
    {
        if(feof(fp))
        {
            printf("end of file\n");
        }
        if(ferror(fp))
        {
            printf("read file error\n");
        }
    }

    if(argc <3)//参数少于两个
    {
        printf("usage: mycp sourcefile destfile\n");
        return -1;
    }
    //分别打开源文件换个目标文件
    if((fps =fopen(argv[1],"r")) == NULL)
    {
        perror("fail to open source file\n");
        return -1;
    }
    if((fpd = fopen(argv[2],"w")) == NULL)
    {
        perror("fail to open dest file\n");
        return -1;

    }
    while ((ch = fgetc(fps)) != EOF)//从源文件读到末尾
    {
        fputc(ch,fpd);//写到目标文件
    }
    fclose(fps);
    fclose(fpd);
//利用fread和fwrite实现文件复制
    if((fps = fopen(argv[1],"r")) == NULL)
    {
        perror("fail to open source file\n");
        return -1;
    }
    if((fpd = fopen(argv[2],"w")) == NULL)
    {
        perror("fail to open dest file\n");
        return -1;
    }
    while ((n =fread(stu,sizeof(STU),2,fps)) > 0)//从源文件读到末尾
    {
        fwrite(stu,sizeof(STU),n,fpd);//写到目标文件
    }
    fclose(fps);
    fclose(fpd);




    return 0;
}
