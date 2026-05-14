#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
void read_file(char *, unsigned int*, unsigned int*, unsigned int*);

int 
main(int argc, char **argv)
{
  unsigned int nlc;
  unsigned int wc;
  unsigned int bc;
  read_file(argv[1], &nlc, &wc, &bc);
  return EXIT_SUCCESS;
}

void
read_file(char* file_name, unsigned int* nlc, unsigned int* wc, unsigned int* bc)
{
  int fd = open(file_name, O_RDONLY);
  if (fd == -1) {
    perror("Failed to open file");
    return;
  }

  ssize_t n;
  char c;
  while((n = read(fd, &c, 1)) == 0) {
    if(c == '\n') nlc++;
    else if (c == ' ') wc++;
    bc++;
  }
  if (n == -1) {
    perror("Failed to read file");
    return;
  }
  int status = close(fd);
  if (status == -1){
    perror("Failed to close file");
    return;
  } 
}
