#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <time.h>

#define FIFO1 "/tmp/fifo_clnt_to_svr"
#define FIFO2 "/tmp/fifo_svr_to_clnt"
#define SIZE 1024

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("사용법: %s <input_file> <mode>\n", argv[0]);
        return 1;
    }

    char *filename = argv[1];
    char *mode = argv[2];
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        perror("파일 열기 실패");
        return 1;
    }

    mkfifo(FIFO1, 0666);
    mkfifo(FIFO2, 0666);

    int fd1 = open(FIFO1, O_WRONLY);
    int fd2 = open(FIFO2, O_RDONLY);

    if (fd1 < 0 || fd2 < 0) {
        perror("fifo open fail");
        return 1;
    }

    time_t start = time(NULL);
    int linecount = 0;
    char strbuf[SIZE];
    char recvbuf[SIZE];

    write(fd1, mode, strlen(mode) + 1);

    while (fgets(strbuf, SIZE, fp)) {
        strbuf[strcspn(strbuf, "\n")] = 0;
        linecount++;
        printf("%d번째 줄 전송중...\n", linecount);

        write(fd1, strbuf, strlen(strbuf) + 1);

        memset(recvbuf, 0, SIZE);
        read(fd2, recvbuf, SIZE);
        printf("%d번째 줄 결과: %s\n", linecount, recvbuf);
    }

    write(fd1, "END", 4);

    time_t end = time(NULL);
    double diff = difftime(end, start);

    printf("=== 처리 통계 ===\n");
    printf("처리 모드: %s\n", mode);
    printf("줄 수: %d줄\n", linecount);
    printf("소요 시간: %.2f초\n", diff);

    fclose(fp);
    close(fd1);
    close(fd2);
    return 0;
}
