cshell: CShell.c CShell_Bulitin.c CShell_Bulitins.h
	gcc -Wall -Wextra -g -o cshell CShell.c CShell_Builtins.c
