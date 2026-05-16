#include <stdio.h>
#include <signal.h>
#include <stdlib.h>

int 
main(int argc, char **argv)
{
  if (argc < 3) {
    fprintf(stderr, "Usage: ./murder <signalNumber> <PID>\n");
    return 0;
  }
  
  pid_t proc_pid = (pid_t)atoi(argv[2]);
  int sig_int = atoi(argv[1]);

  if (kill(proc_pid, sig_int) == -1){
    perror("kill");
    exit(EXIT_FAILURE);
  }
}
  
