#include <stdio.h>
#include <signal.h>
#include <stdlib.h>
#include <unistd.h>

#include "sigwatch.h"

volatile sig_atomic_t sigint = 0;

int 
main(int argc, char **argv)
{
  struct sigaction sa;
  sa.sa_handler = handler;
  sigemptyset(&sa.sa_mask);
  sa.sa_flags = 0;

  if (sigaction(SIGINT, &sa, NULL) == -1) {
    perror("sigaction");
    exit(EXIT_FAILURE);
  }
  if(sigaction(SIGUSR1, &sa, NULL) == -1){
    perror("sigaction");
    exit(EXIT_FAILURE);
  }
  if(sigaction(SIGWINCH, &sa, NULL) == -1){
    perror("sigaction");
    exit(EXIT_FAILURE);
  }

  while(1){
    pause();
    if(sigint){
      sigint = 0;
      printf("GOT SIGINT/Ctrl-C\n");
    }
    
  }
}

static void
handler(int signal)
{
  if (signal == SIGINT) {
    sigint = 1;
  }
  else if(signal == SIGUSR1){
    const char msg[] = "this is my custom handler\n";
    write(0, msg, sizeof(msg)-1);
  }
  else if(signal == SIGWINCH){
    const char msg[] = "window was resized...\n";
    write(0, msg, sizeof(msg)-1);
  }
}
