#ifndef CSHELL_BULITINS_H
#define CSHELL_BULITINS_H

int csl_cd(char **args);
int csl_help(char **args);
int csl_exit(char **args);

extern char *builtin_str[];
extern int (*builtin_func[])(char **);

int csl_num_builtins(void);

#endif
