#include "kernel/types.h"
#include "user/user.h"
#include "kernel/param.h"

int main(int argc, char *argv[]) {
    if(argc < 2) {
        fprintf(2, "Usage: xargs <command> [args...]\n");
        exit(1);
    }
    char* base_cmd = argv[1];
    char* base_argv[MAXARG] = {base_cmd};  // 拷贝原始命令的参数
    for(int i = 2; i < argc && i < MAXARG; i++) {
        base_argv[i - 1] = argv[i];
    }
    char all_argv[512] = {0};
    char outside_argv[512];
    while(read(0, all_argv, sizeof(outside_argv)) > 0) {
        for(int i = 0, j = 0; all_argv[i]; i++, j++){
            if(all_argv[i] != '\n'){
                outside_argv[j] = all_argv[i];  // 读取管道中的参数
            }
            else{
                outside_argv[j] = all_argv[i];
                outside_argv[j + 1] = 0;
                j = -1;
                // 给outside_argv的最后一个参数的最后添加一个空格（便于处理）
                int len = strlen(outside_argv);
                if(len > 0) {
                    outside_argv[len - 1] = ' ';
                    outside_argv[len] = '\n';
                    outside_argv[len + 1] = 0;  // 确保以'\n'结尾
                }
                // printf("%s", outside_argv); 
                int pid = fork();
                if(pid < 0) {
                    fprintf(2, "xargs: fork failed\n");
                    exit(1);
                }
                else if(pid == 0){
                    // 子进程执行base_cmd
                    // printf("%s", outside_argv);
                    // printf("hello");
                    char os_args[512] = {0};
                    // printf("test1\n");
                    int os_argc = 0;
                    for(int i = 0, j = 0; outside_argv[i] != '\n'; i++, j++){  // 先把管道中传入的新参数附加到base_argv中
                        // char ch = outside_argv[i];
                        // write(1, &ch, 1);
                        // write(1, "\n", 1);
                        if(outside_argv[i] != ' '){
                            os_args[j] = outside_argv[i];
                            // printf("%s\n", os_args);
                        }
                        else {
                            os_args[j] = 0;
                            // printf("%s\n", os_args);
                            j = -1;
                            // printf("test1\n");
                            char* cp = malloc(strlen(os_args) + 1);
                            if(cp == 0) {
                                fprintf(2, "xargs: malloc failed\n");
                                exit(1);  
                            }
                            strcpy(cp, os_args);
                            base_argv[argc - 1 + os_argc] = cp;  // 把新参数添加到base_argv中
                            // printf("test2\n");
                            strcpy(os_args, "");  // 清空os_args
                            os_argc++;
                        }
                    }
                    // printf("test2\n");
                    // char full_cmd[512] = {0}, *p;
                    // strcpy(full_cmd, base_cmd);
                    // p = full_cmd + strlen(full_cmd);
                    // for(int i = 0; base_argv[i]; i++){
                    //     *p++ = ' ';
                    //     strcpy(p, base_argv[i]);
                    //     p += strlen(base_argv[i]);
                    // }
                    // printf("Executing: %s\n", full_cmd);
                    // printf("base_cmd = %s\n", base_cmd);
                    // for(int i = 0; base_argv[i]; i++) {
                    //     printf("base_argv[%d] = %s\n", i, base_argv[i]);
                    // }
                    int result = exec(base_cmd, base_argv);
                    // 如果exec失败，输出错误信息并退出
                    if(result < 0) {
                        fprintf(2, "xargs: exec failed\n");
                        exit(1);
                    }
                }
                else {
                    // 父进程等待子进程
                    wait(0);
                }
            }
        }
    }
    exit(0);
}