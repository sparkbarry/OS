#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <time.h>

#define DEVICE "/dev/lab8"

static long diff_ms(struct timespec a, struct timespec b)
{
    return (b.tv_sec - a.tv_sec) * 1000 + (b.tv_nsec - a.tv_nsec) / 1000000;
}

// usage: ./lab8_test
int main(int argc, char *argv[])
{
    int delay_ms = 1000;
    int chunk = 100;

    char text[256];
    int used = 0;
    struct timespec before, after;

    // time before open()
    clock_gettime(CLOCK_MONOTONIC, &before);

    int fd = open(DEVICE, O_RDONLY);
    if (fd == -1)
    {
        perror("open " DEVICE);
        return 1;
    }

    usleep(delay_ms * 1000);

    // read until the driver reports EOF (returns 0)
    while (used < (int)sizeof(text) - 1)
    {
        int want = chunk > (int)sizeof(text)-1-used
        ? sizeof(text)-1-used
        : chunk;

        ssize_t got = read(fd, text + used, want);
        if (got == -1)
        {
            perror("read");
            return 1;
        }
        if (got == 0)
        {
            break;
        }
        // the driver measures at the first read, so we stop our clock there too
        if (used == 0)
        {
            clock_gettime(CLOCK_MONOTONIC, &after);
        }
        used = used + got;
    }
    text[used] = '\0';

    unsigned int driver_ms = 0;
    int driver_pid = 0;
    if (sscanf(text, "Elapsed time: %u ms\nPID: %d", &driver_ms, &driver_pid) != 2)
    {
        printf("unexpected text from driver:\n%s", text);
        return 1;
    }

    printf("text read from %s:\n%s", DEVICE, text);
    printf("elapsed time measured by user program: %ld ms\n", diff_ms(before, after));
    printf("elapsed time reported by driver:       %u ms\n", driver_ms);
    printf("process ID reported by driver:         %d\n", driver_pid);
    printf("process ID from getpid():              %d\n", getpid());
    return 0;
}
