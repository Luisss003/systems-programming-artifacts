#ifndef MY_LOGIN_H
#define MY_LOGIN_H

#include <sys/types.h>

uid_t get_uid_from_username(char *username);
char* getPasswrd(void);
void validate_password(char* username, char* password);

#endif
