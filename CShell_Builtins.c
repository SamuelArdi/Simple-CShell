#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>

#include "CShell_Builtins.h"

// Function declarations for the builtins shell commands
int csl_cd(char **args);
int csl_help(char **args);
int csl_exit(char **args);

// list of builtin commands followed by their corresponding functions
char *builtin_str[] = {"cd", "help", "exit"};

int (*builtin_func[])(char **) = {&csl_cd, &csl_help, &csl_exit};

/* int csl_num_builtins(void) { return sizeof(builtin_str) / sizeof(char *); } */

// builtin function implementations
int csl_cd(char **args) {
  const char *dir = args[1] ? args[1] : getenv("HOME");
  
  if (args[1] == NULL) {
    fprintf(stderr, "CShell: expected argument to \"cd\"\n");
  } else {
    if (chdir(args[1]) != 0) {
      perror("CShell");
    }
  }
  
  return 1;
}

int csl_help(char **args) {
  int i;
  printf("Samuel Ardi's Simple CShell\n");
  printf("Type program names and arguments, and hit enter.\n");
  printf("The following are built in:\n");

  for (i = 0; i < csl_num_builtins(); i++) {
    printf(" %s\n", builtin_str[i]);
  }

  // NOTE: might need to change this when porting to windows
  printf("Use the man command for information on other programs.\n");
  return 1;
}

int csl_exit(char **args) {
  return 0;
}
