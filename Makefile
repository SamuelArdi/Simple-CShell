cshell: CShell.c CShell_Builtins.c CShell_Builtins.h
	gcc -Wall -Wextra -std=c99 -g -o cshell CShell.c CShell_Builtins.c
