#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct page_entry
{
  int frame_number;
  int present;
  int reference;
};

void PageTraceGenerator(int *trace, int n, int p)
{
  for (int k = 0; k < n; k = k + 1)
  {
    trace[k] = rand() % p;
  }
}

// hand is the frame that was loaded the earliest (head of the FIFO queue).
// A page with reference bit 1 gets a second chance: clear the bit and move on.
int FindVictim(struct page_entry *page_table, int p, int f, int *hand)
{
  while (1)
  {
    int page = 0;
    while (page < p && !(page_table[page].present && page_table[page].frame_number == *hand))
    {
      page = page + 1;
    }
    *hand = (*hand + 1) % f;

    if (page_table[page].reference == 0)
    {
      return page;
    }
    page_table[page].reference = 0;
  }
}

int Simulate(int *trace, int n, int p, int f)
{
  struct page_entry *page_table = malloc(p * sizeof(struct page_entry));
  for (int k = 0; k < p; ++k)
  {
    page_table[k].frame_number = -1;
    page_table[k].present = 0;
    page_table[k].reference = 0;
  }

  // frames 0 .. f-1 are given out in order, so only a counter is needed
  int num_frames_avail = f;
  int num_page_faults = 0;
  int hand = 0;

  for (int k = 0; k < n; k = k + 1)
  {
    int page = trace[k];

    if (!page_table[page].present)
    {
      num_page_faults = num_page_faults + 1;

      int frame;
      if (num_frames_avail > 0)
      {
        frame = f - num_frames_avail;
        num_frames_avail = num_frames_avail - 1;
      }
      else
      {
        // no free frame, the new page takes the frame of the victim
        int victim = FindVictim(page_table, p, f, &hand);
        frame = page_table[victim].frame_number;
        page_table[victim].frame_number = -1;
        page_table[victim].present = 0;
        page_table[victim].reference = 0;
      }
      page_table[page].frame_number = frame;
      page_table[page].present = 1;
    }
    page_table[page].reference = 1;
  }

  free(page_table);
  return num_page_faults;
}

int main(int argc, char *argv[])
{
  if (argc != 3)
  {
    printf("usage: %s n p\n", argv[0]);
    return 1;
  }
  int n = atoi(argv[1]);
  int p = atoi(argv[2]);
  if (n < 16 || p < 8)
  {
    printf("n must be at least 16 and p must be at least 8\n");
    return 1;
  }

  int *trace = malloc(n * sizeof(int));
  srand(time(NULL));

  PageTraceGenerator(trace, n, p);

  printf("page trace:");
  for (int k = 0; k < n; k = k + 1)
  {
    printf(" %d", trace[k]);
  }
  printf("\n");

  FILE *csv = fopen("lab10.csv", "w");
  fprintf(csv, "frames,page_faults\n");
  printf("frames  page faults\n");
  for (int f = 4; f <= p; f = f + 1)
  {
    int faults = Simulate(trace, n, p, f);
    printf("%6d  %11d\n", f, faults);
    fprintf(csv, "%d,%d\n", f, faults);
  }

  fclose(csv);
  free(trace);
  return 0;
}
