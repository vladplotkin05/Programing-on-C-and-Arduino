// #include <stdio.h>
#include <stddef.h>

struct command* create_command(char* name, char* description, char* pattern, size_t nmatch) ;


struct command* destroy_command(struct command* command) ;