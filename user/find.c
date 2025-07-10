#include "kernel/types.h"
#include "user/user.h"
#include "kernel/stat.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"

void find(char* source, char *target) {
    // printf("test\n");
    int fd = open(source, O_RDONLY);
    if(fd < 0) {
        fprintf(2, "find: cannot open %s\n", source);
        return;  
    }
    struct stat st;
    if(fstat(fd, &st) < 0){
        fprintf(2, "find: cannot stat %s\n", source);
        close(fd);
        return;
    }
    switch(st.type){
    case T_DEVICE:
    case T_FILE:
        // printf("find: %s is not a directory\n", source);
        break;
    case T_DIR: 
        char buf[512], *p;
        if(strlen(source) + 1 + DIRSIZ + 1 > sizeof buf){
            printf("find: source too long\n");
            break;
        }
        struct dirent de;
        strcpy(buf, source);
        p = buf+strlen(buf);
        *p++ = '/';
        while(read(fd, &de, sizeof(de)) == sizeof(de)){
            if(de.inum == 0 || strcmp(de.name, ".") == 0 || strcmp(de.name, "..") == 0)
                continue;
            memmove(p, de.name, DIRSIZ);
            p[DIRSIZ] = 0;
            // printf("%s\n", buf);
            if(stat(buf, &st) < 0){
                printf("ls: cannot stat %s\n", buf);
                continue;
            }
            if(strcmp(de.name, target) == 0){
                printf("%s\n", buf);
            }
            if(st.type == T_DIR){
                find(buf, target);
            }
        }
        break;

    }
    close(fd);
}

int main(int argc, char *argv[]) {
    if(argc <= 2) {
        fprintf(2, "Usage: find <source> <target>\n");
        exit(1);
    }
    
    find(argv[1], argv[2]);
    exit(0);
}