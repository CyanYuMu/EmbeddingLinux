#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_INPUT 1024
#define MAX_ARGS 64

int main() {
    char input[MAX_INPUT];
    char *argv[MAX_ARGS];
    pid_t pid;
    int status;

    while (1) {
        // 1. 打印提示符
        printf("mysh> ");
        fflush(stdout);

        // 2. 读取用户输入
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break; // Ctrl+D 退出
        }

        // 去掉换行符
        input[strcspn(input, "\n")] = '\0';

        // 3. 如果输入 exit 就退出 shell
        if (strcmp(input, "exit") == 0) {
            printf("bye!\n");
            break;
        }

        // 4. 解析输入，把命令分割成 argv[]
        int i = 0;
        char *token = strtok(input, " ");
        while (token != NULL && i < MAX_ARGS - 1) {
            argv[i++] = token;
            token = strtok(NULL, " ");
        }
        argv[i] = NULL;  // execve 需要 NULL 结尾

        if (argv[0] == NULL) {
            continue; // 用户只敲了回车，跳过
        }

        // 5. fork 子进程
        pid = fork();
        if (pid == 0) {
            // 子进程：执行命令
            char path[128] = "/bin/";
            strcat(path, argv[0]);

            execve(path, argv, NULL);
            perror("execve"); // 如果失败打印错误
            exit(1);
        } else if (pid > 0) {
            // 父进程：等待子进程
            waitpid(pid, &status, 0);
        } else {
            perror("fork");
        }
    }

    return 0;
}
