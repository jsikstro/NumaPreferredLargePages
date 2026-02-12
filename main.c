
#define _GNU_SOURCE
#include <stdio.h>
#include <sys/mman.h>
#include <linux/memfd.h>
#include <stdlib.h>
#include <unistd.h>

#include <numa.h>

static const size_t LARGE_PAGE_SIZE = 2 * 1024 * 1024;

int main(int argc, char** argv) {

  int numa_node = atoi(argv[1]);

  // Create file
  const int fd = memfd_create("myheap", MFD_CLOEXEC | MFD_HUGETLB | MFD_HUGE_2MB);
  if (fd == -1) {
    perror("Failed to create file");
    exit(1);
  }

  if (ftruncate(fd, LARGE_PAGE_SIZE) == -1) {
    perror("Failed to truncate file");
    exit(1);
  }

  // File mapping
  void* const initial_addr = mmap(NULL, LARGE_PAGE_SIZE, PROT_READ|PROT_WRITE, MAP_SHARED, fd, 0);
  if (initial_addr == MAP_FAILED) {
    perror("Failed to mmap file mapping");
    exit(1);
  }

  numa_set_preferred(numa_node);

  if (madvise(initial_addr, LARGE_PAGE_SIZE, MADV_POPULATE_WRITE) == -1) {
    perror("Failed to back the initial large pages, as expected");
  }

  numa_set_preferred(-1);

  int c = getchar();

  return 0;
}
