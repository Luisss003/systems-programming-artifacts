#include "kitten.h"

#include <stdio.h>
#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>

int 
main(int argc, char **argv) 
{ 
  if (argc < 2) {
    read_stdin();    
  } 
  else {
    for(int i = 1; i < argc; i++) {
      read_file(argv[i]);
    } 
  }
  return EXIT_SUCCESS;
}

void 
read_stdin() 
{
    char buf[BUF_MAX];
    ssize_t n;
  
    while((n = read(0, buf, BUF_MAX-1)) > 0){
      ssize_t written = 0;
      while (written < n){
        ssize_t w = write(1, buf+written, n - written);
        if (w == -1) {
          perror("Failed to write to stdout");
        }
      written += w;
      }
    } 
    if (n == -1){
      perror("read"); 
      exit(EXIT_FAILURE);
    }
}

void 
read_file(char * file_name)
{
    char buf[BUF_MAX];
    ssize_t n;
    int open_fd = open(file_name, O_RDONLY);
    if (open_fd == -1) {
      perror("failed to open file\n");
      return; 
  }

    while((n = read(open_fd, buf, BUF_MAX)) > 0){
      ssize_t written = 0;
      while(written < n) {
        ssize_t w = write(1, buf + written, n - written);
        if (w == -1) {
          perror("failed to write to file\n");
          return;
        }
        written += w;
      }
    }

    if (n == -1) {
      fprintf(stderr, "Failed to open %s\n", file_name);
      return;
    }

    int status = close(open_fd);
    if (status == -1) {
      fprintf(stderr, "Failed to close %s\n", file_name);
      return;
    } 
}
