#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"

int main(int argc, char* argv[]){
    int sleep_time;
    if(argc <= 1){
        fprintf(1, "sleep命令需要一个参数：sleep_time\n");
        exit(1);
    }
    sleep_time = atoi(argv[1]);
    sleep(sleep_time);
    exit(0);
}