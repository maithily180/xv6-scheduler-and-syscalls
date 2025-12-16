#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fcntl.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  int fd;
  char buf[100];
  int initial_count, final_count;
  
  initial_count = getreadcount();
  printf("Initial read count: %d\n", initial_count);
  
  fd = open("testfile.txt", O_CREATE | O_WRONLY);
  if (fd < 0) {
    printf("Failed to create test file\n");
    exit(1);
  }
  
  for (int i = 0; i < 100; i++) {
    write(fd, "a", 1);
  }
  close(fd);
  
  fd = open("testfile.txt", O_RDONLY);
  if (fd < 0) {
    printf("Failed to open test file for reading\n");
    exit(1);
  }
  
  int bytes_read = read(fd, buf, 100);
  close(fd);
  
  final_count = getreadcount();
  printf("Final read count: %d\n", final_count);
  printf("Bytes read in this test: %d\n", bytes_read);
  printf("Increase in read count: %d\n", final_count - initial_count);
  
  if (final_count - initial_count == bytes_read) {
    printf("SUCCESS: Read count increased correctly by %d bytes\n", bytes_read);
  } else {
    printf("ERROR: Expected increase of %d but got %d\n", bytes_read, final_count - initial_count);
  }
  
  unlink("testfile.txt");
  
  exit(0);
}



