#include<stdio.h>
#include<string.h> // strcmp 

#include "command.h" 
#include "cat.h"
#include "ls.h"
#include "echo.h"
#include "cp.h"

// 명령어를 enum 정의 해두고 사용 
typedef enum {
	CMD_UNKNOWN, 
	CMD_CAT,
	CMD_LS, 
	CMD_ECHO,
	CMD_CP, 
	CMD_EXIT
} Command; 

Command parse_command(const char* command){
	if (strcmp(command, "cat") == 0)
		return CMD_CAT; 
	if (strcmp(command, "ls") == 0) 
		return CMD_LS; 
	if (strcmp(command, "echo") == 0)
		return CMD_ECHO;  	
	if (strcmp(command, "cp") == 0) 
		return CMD_CP; 
	if (strcmp(command, "exit") == 0) 
		return CMD_EXIT;
	else 
		return CMD_UNKNOWN; 
}

void test_print_argv(char* argv[]) {
	for(size_t i = 0; argv[i] != NULL; i++) {
		printf("[%ld] argv: %s \n", i, argv[i]); 
	}
}

int execute_command(char* argv[]) {
	printf("execute_command\n"); 
	test_print_argv(argv);

	char* command = argv[0];
	printf("execute this command: %s\n", command); 

	Command com = parse_command(command); 
	printf("com: %d\n", com); 

	switch(com) {
		case CMD_CAT:
			cat(argv[1]); 
			break; 
		case CMD_LS:
			ls(argv[1]);
			break; 
		case CMD_CP:
			copy(argv[1], argv[2]); 
			break; 
		case CMD_ECHO: 
			echo(argv[1]); 
			break; 
		default: 
			printf("unknown command"); 
			break; 
	}

	printf("execute_command success\n"); 
	return 1; 
}
