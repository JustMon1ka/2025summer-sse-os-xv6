// user/primes.c
#include "kernel/types.h"
#include "user/user.h"

static int itoa(int x, char *buf) {
    int i = 0, neg = 0;
    if (x < 0) { neg = 1; x = -x; }
    do {
        buf[i++] = '0' + (x % 10);
        x /= 10;
    } while (x);
    if (neg) buf[i++] = '-';
    for (int j = 0; j < i/2; j++) {
        char t = buf[j];
        buf[j] = buf[i-1-j];
        buf[i-1-j] = t;
    }
    buf[i] = 0;
    return i;
}

static void print_prime(int p) {
    char buf[32];
    int pos = 0;
    const char *pre = "prime ";
    for (const char *s = pre; *s; s++)
        buf[pos++] = *s;
    pos += itoa(p, buf + pos);
    buf[pos++] = '\n';
    write(1, buf, pos);
}

void find_primes(int nums_pipe[]) __attribute__((noreturn));
void find_primes(int nums_pipe[]) {
    int num, prime;

    // 1) 关闭传入管道的写端，只读
    close(nums_pipe[1]);

    // 2) 读出当前的 prime；若已读完，退出
    int n = read(nums_pipe[0], &prime, sizeof(int));
    if (n <= 0) {
        close(nums_pipe[0]);
        exit(0);
    }
    print_prime(prime);

    // 3) 创建新管道用于传递过滤后的数字
    int new_pipe[2];
    pipe(new_pipe);

    int pid = fork();
    if (pid < 0) {
        exit(1);
    }

    if (pid == 0) {
        // 子进程：只读 new_pipe
        close(new_pipe[1]);
        // 这里必须关闭上一层管道的读端，避免残留读句柄
        close(nums_pipe[0]);
        // 递归
        find_primes(new_pipe);   // 永不返回
    }

    // 父进程：只写 new_pipe
    close(new_pipe[0]);
    while ((n = read(nums_pipe[0], &num, sizeof(int))) > 0) {
        if (num % prime != 0) {
            write(new_pipe[1], &num, sizeof(int));
        }
    }

    // 清理
    close(nums_pipe[0]);
    close(new_pipe[1]);
    wait(0);
    exit(0);
}

int main(int argc, char *argv[]) {
    int mp[2];
    pipe(mp);

    int pid = fork();
    if (pid < 0) {
        exit(1);
    }
    if (pid == 0) {
        close(mp[1]);
        find_primes(mp);
    } else {
        close(mp[0]);
        for (int i = 2; i <= 280; i++) {
            write(mp[1], &i, sizeof(int));
        }
        close(mp[1]);
        wait(0); // 等待根子进程
        exit(0);
    }
}
