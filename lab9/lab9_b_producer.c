#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <errno.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>

#define BUF_SZ 5
#define SHM_NAME "/lab9_shm"
#define INIT_VALUE ('C' + 'Y' / 10.0)

struct shared_area
{
  int produced;
  int consumed;
  double buffer[BUF_SZ];
};

int n = 1;
double d = 1;

void pause_ms(int ms)
{
  struct timespec delay;
  delay.tv_sec = ms / 1000;
  delay.tv_nsec = (ms % 1000) * 1000000L;
  while (nanosleep(&delay, &delay) == -1)
  {
    if (errno != EINTR)
    {
      exit(1);
    }
  }
}

int main(int argc, char *argv[])
{
  if (argc != 3)
  {
    printf("usage: %s n d\n", argv[0]);
    return 1;
  }
  n = atoi(argv[1]);
  d = atof(argv[2]);
  if (n <= 1)
  {
    printf("n must be bigger than 1\n");
    return 1;
  }

  int fd = shm_open(SHM_NAME, O_CREAT | O_RDWR, 0666);
  if (fd == -1)
  {
    perror("shm_open");
    return 1;
  }
  if (ftruncate(fd, sizeof(struct shared_area)) == -1)
  {
    perror("ftruncate");
    return 1;
  }
  struct shared_area *shared = mmap(NULL, sizeof(struct shared_area),
                                    PROT_READ | PROT_WRITE,
                                    MAP_SHARED, fd, 0);
  if (shared == MAP_FAILED)
  {
    perror("mmap");
    return 1;
  }
  close(fd);

  printf("producer pid %d\n", getpid());
  printf("producer: start address of shared buffer = %p\n", (void *)shared->buffer);
  printf("producer: address of n = %p\n", (void *)&n);
  fflush(stdout);

  srand(time(NULL));
  for (int k = 0; k < n; k = k + 1)
  {
    if (k > 0)
    {
      pause_ms(rand() % 7000);
    }
    float value = INIT_VALUE + k * d;

    while (k - shared->consumed >= BUF_SZ)
    {
      pause_ms(1);
    }
    shared->buffer[k % BUF_SZ] = value;
    shared->produced = k + 1;
  }

  munmap(shared, sizeof(struct shared_area));
  return 0;
}
