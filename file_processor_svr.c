#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <ctype.h>
#include <time.h>

#define FIFO1 "/tmp/fifo_clnt_to_svr"
#define FIFO2 "/tmp/fifo_svr_to_clnt"
#define SIZE 1024

int main() {
    int fd1, fd2;
    char buf[SIZE];
    char mode[50];
    int linecount = 0;

    mkfifo(FIFO1, 0666);
    mkfifo(FIFO2, 0666);

    fd1 = open(FIFO1, O_RDONLY);
    fd2 = open(FIFO2, O_WRONLY);

    if (fd1 < 0 || fd2 < 0) {
        perror("fifo open fail");
        return 1;
    }

    // 모드 먼저 받기
    read(fd1, mode, sizeof(mode));

    while (1) {
        memset(buf, 0, SIZE);
        int n = read(fd1, buf, SIZE);
        if (n <= 0) continue;

        if (strcmp(buf, "END") == 0)
            break;

        linecount++;
        printf("%d번째 줄 처리중...\n", linecount);

        char sendbuf[SIZE];
        memset(sendbuf, 0, SIZE);

        if (strcmp(mode, "count") == 0) {
            int chars = strlen(buf);
            int words = 0;
            int inword = 0;
            for (int i = 0; i < chars; i++) {
                if (buf[i] == ' ' || buf[i] == '\t' || buf[i] == '\n')
                    inword = 0;
                else if (!inword) {
                    inword = 1;
                    words++;
                }
            }
            sprintf(sendbuf, "Line %d: %d chars, %d words", linecount, chars, words);
        } 
        else if (strcmp(mode, "upper") == 0) {
            for (int i = 0; buf[i]; i++)
                buf[i] = toupper(buf[i]);
            sprintf(sendbuf, "%s", buf);
        } 
        else if (strcmp(mode, "lower") == 0) {
            for (int i = 0; buf[i]; i++)
                buf[i] = tolower(buf[i]);
            sprintf(sendbuf, "%s", buf);
        } 
        else if (strcmp(mode, "reverse") == 0) {
            int len = strlen(buf);
            for (int i = 0; i < len / 2; i++) {
                char tmp = buf[i];
                buf[i] = buf[len - i - 1];
                buf[len - i - 1] = tmp;
            }
            sprintf(sendbuf, "%s", buf);
        } 
        else {
            strcpy(sendbuf, "mode error");
        }

        write(fd2, sendbuf, strlen(sendbuf) + 1);
    }

    close(fd1);
    close(fd2);
    unlink(FIFO1);
    unlink(FIFO2);
    return 0;
}
