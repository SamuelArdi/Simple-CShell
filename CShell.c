#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

#include "CShell_Builtins.h"

#define CSL_RL_BUFSIZE 1024
#define CSL_TOK_BUFSIZE 64
#define CSL_TOK_DELIM " \t\r\n\a"

// TODO: add support to windows
int csl_launch(char **args) {
  pid_t pid;
  int status;

  pid = fork();
  if (pid == 0) {
    signal(SIGINT, SIG_DFL);
    if (execvp(args[0], args) == -1) {
      perror("CShell");
    }
    exit(EXIT_FAILURE);
  } else if (pid < 0) {
    perror("CShell");
  } else {
    do {
      waitpid(pid, &status, WUNTRACED);
    } while (!WIFEXITED(status) && !WIFSIGNALED(status));
  }

  return 1;
}

int csl_execute(char **args) {
  int i;

  if (args[0] == NULL) {
    return 1;
  }

  for (i = 0; i < csl_num_builtins(); i++) {
    if (strcmp(args[0], builtin_str[i]) == 0) {
      return (*builtin_func[i])(args);
    }
  }

  return csl_launch(args);
}

char **csl_split_line(char *line) {
  int bufsize = CSL_TOK_BUFSIZE, position = 0;
  char **tokens = malloc(bufsize * sizeof(char *));
  char *token;

  if (!tokens) {
    fprintf(stderr, "CShell: allocation error\n");
    exit(EXIT_FAILURE);
  }

  token = strtok(line, CSL_TOK_DELIM);
  while (token != NULL) {
    tokens[position] = token;
    position++;

    if (position >= bufsize) {
      bufsize += CSL_TOK_BUFSIZE;
      tokens = realloc(tokens, bufsize * sizeof(char *));
      if (!tokens) {
        fprintf(stderr, "CShell: allocation error\n");
        exit(EXIT_FAILURE);
      }
    }

    token = strtok(NULL, CSL_TOK_DELIM);
  }
  tokens[position] = NULL;
  return tokens;
}

char *csl_read_line(void) {
  // TODO: change to readline
  int bufsize = CSL_RL_BUFSIZE;
  int position = 0;
  char *buffer = malloc(sizeof(char) * bufsize);
  int c; // not char because ~EOF~ is an INT not CHAR

  if (!buffer) {
    fprintf(stderr, "CShell: allocation error\n");
    exit(EXIT_FAILURE);
  }

  while (1) {
    c = getchar();

    // fix Ctrl-D, ran out piped input from looping the shell forever
    if (c == EOF && position == 0) {
      free(buffer);
      return NULL;
    }

    // replace with ~null~ character if it hits a ~EOF~ char
    // basically change the end of the string to ~
    if (c == EOF || c == '\n') {
      buffer[position] = '\0';
      return buffer;
    } else {
      buffer[position] = c;
    }
    position++;

    // reallocate if the it exceeded the buffer
    if (position >= bufsize) {
      bufsize += CSL_RL_BUFSIZE;
      buffer = realloc(buffer, bufsize);
      if (!buffer) {
        fprintf(stderr, "CShell: allocation error\n");
        exit(EXIT_FAILURE);
      }
    }
  }
}

void csl_loop(void) {
  char *line;
  char **args;
  int status;

  do {
    printf("> ");
    line = csl_read_line();
    if (line == NULL) {
      printf("\n");
      exit(EXIT_FAILURE);
    }
    
    args = csl_split_line(line);
    status = csl_execute(args);

    free(line);
    free(args);
  } while (status);
}

int main(int argc, char **argv) {
  signal(SIGINT, SIG_IGN);
  
  // load config files

  // command 
  csl_loop();

  // perform shutdown/cleanup

  return EXIT_SUCCESS;
}
