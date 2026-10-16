
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <time.h>

int compare(const void *a, const void *b)
{
    return (*(int *)b - *(int *)a);
}

int main(int argc, char *argv[])
{
    if (argc != 2 || atoi(argv[1]) <= 0)
        return 1;

    int n = atoi(argv[1]);
    int *a = malloc(n * sizeof(int));
    int *b = malloc(n * sizeof(int));

    srand(time(NULL));

    for (int i = 0; i < n; i++)
        a[i] = rand() % 100;

    printf("Original: ");
    for (int i = 0; i < n; i++)
        printf("%d ", a[i]);
    printf("\n");

    int p[2];
    pipe(p);

    char *fifo = "/tmp/lab_fifo_7";
    mkfifo(fifo, 0666);

    pid_t pid = fork();

    if (pid == 0)
    {
        close(p[0]);

        int fd = open(fifo, O_RDONLY);
        read(fd, b, n * sizeof(int));
        close(fd);

        qsort(b, n, sizeof(int), compare);

        write(p[1], b, n * sizeof(int));
        close(p[1]);

        free(a);
        free(b);
        exit(0);
    }

    close(p[1]);

    int fd = open(fifo, O_WRONLY);
    write(fd, a, n * sizeof(int));
    close(fd);
    unlink(fifo);

    read(p[0], b, n * sizeof(int));
    close(p[0]);

    wait(NULL);

    printf("Sorted: ");
    for (int i = 0; i < n; i++)
        printf("%d ", b[i]);
    printf("\n");

    free(a);
    free(b);

    return 0;
}
