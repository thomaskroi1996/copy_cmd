#include <stdio.h>
// open syscall
#include <fcntl.h>
// write syscall
#include <unistd.h>
// statsbuffer for mode
#include <sys/stat.h>

#define BUF_SIZE 64

int main(int argc, char *argv[]) {
  if (argc == 1) {
    printf("please specify source and destination");
    return 0;
  }
  if (argc == 2) {
    printf("missing destination argument");
    return 0;
  }

  // file buffer
  char buf[BUF_SIZE];
  int n;

  // struct to hold file stats
  struct stat stat_;

  // check stats for file (for mode and permissions)
  stat(argv[1], &stat_);

  int source_fd = open(argv[1], O_RDONLY, 0);
  int target_fd = creat(argv[2], stat_.st_mode);

  // loop while bytes read is > 0
  while ( (n = read(source_fd, buf, BUF_SIZE)) > 0 )
  {
    write(target_fd, buf, n);
  }

}
