#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"

int main(int argc, char* argv[]){
    int pipe_p2c[2];
    int pipe_c2p[2];

    pipe(pipe_p2c);
    pipe(pipe_c2p);

    int c_pid = fork();
    if(c_pid < 0){
        fprintf(1, "子进程创建异常！\n");
        exit(1);
    }
    else if(c_pid == 0){  // 子进程
        char buf[5];
        read(pipe_p2c[0], &buf, 5);
        printf("%d: received %s\n", getpid(), buf);
        write(pipe_c2p[1], "pong", 5);
        exit(0);
    }
    else{  // 父进程
        char buf[5];
        write(pipe_p2c[1], "ping", 5);
        read(pipe_c2p[0], &buf, 5);
        printf("%d: received %s\n", getpid(), buf);
        wait(0);  // 等待子进程结束
        exit(0);
    }
}