#include <asm-generic/errno-base.h>
#include <unistd.h>
#include <pwd.h>
#include <stdlib.h>
#include <stdio.h>
#include <termios.h>
#include <string.h>
#include <shadow.h>
#include <errno.h>
#include <crypt.h>

#include "my_login.h"

int 
main(int argc, char **argv)
{
  char username[64];
  printf("Enter your username: ");
  fflush(stdout);

  fgets(username, 64, stdin);
  username[strcspn(username, "\n")] = '\0';  
  uid_t pwd = get_uid_from_username(username);
  char* password_plain = getPasswrd();
  fflush(stdout);
  validate_password(username, password_plain);
}


uid_t
get_uid_from_username( char *username)
{
  struct passwd* pwd = getpwnam(username);
  if (pwd == NULL) {
    perror("Failed to fetch passwd struct");
    exit(EXIT_FAILURE);
  }

  return pwd->pw_uid;
}

char *
getPasswrd()
{
  struct termios oflags, nflags;
  char* password = malloc(128);
  tcgetattr(fileno(stdin), &oflags);
  nflags = oflags;
  nflags.c_lflag &= ~ECHO;
  nflags.c_lflag |= ECHONL;
  if (tcsetattr(fileno(stdin), TCSANOW, &nflags) != 0) {
    perror("tcsetattr");
    return NULL;
  }

  printf("Enter your password");
  fgets(password, 128, stdin);
  password[strcspn(password, "\n")] = '\0';

  if(tcsetattr(fileno(stdin), TCSANOW, &oflags) != 0) {
    perror("tcsetattr");
    return NULL;
  }
  return password;
}

void
validate_password(char* username, char* password){
  struct spwd* shadow = getspnam(username);
  if(shadow == NULL){
    perror("getspnam");
    exit(EXIT_FAILURE);
  }

  char *encrypted;
  if (shadow == NULL && errno == EACCES){
    perror("No permissoin to access shadow");
    exit( EXIT_FAILURE);
  }

  encrypted = crypt(password, shadow->sp_pwdp);
  if(encrypted == NULL) {
    perror("crypt");
    exit(EXIT_FAILURE);
  }
  if((strcmp(encrypted, shadow->sp_pwdp) == 0)){
    printf("Correct password\n"); 
  }
  else{
    printf("Incorrect password");
  }
}
