#include<stdio.h>  // getline, fflush() 
#include<stdlib.h> // EXIT_SUCCESS, EXIT_FAILURE
#include<string.h> // strtok 
#include<sys/types.h> // pid_t 
#include<sys/wait.h> // waitpid() 
#include<errno.h> // errno, EINTR 
#include<unistd.h> // fork(), execvp(), _exit() 

#include "sh_collor.h"
#include "commander.h"
#include "logger.h"
#include "cwd.h"

int MAX_INPUT_SIZE = 64; 

int main(int argc, char* argv[]) {
	printf("%d\n", argc);
	printf("%s\n", argv[0]); 

	// 전역 로거 초기화 
	logger_init(); 
	atexit(logger_close);

	log_info("start shell"); 

	char* input = NULL; 
	while(1) {
		char* cwd = cwd(); 
		if (cwd == NULL) {
			cwd = "XXX"; 
		}
		printf(COLOR_BLUE "boyshell#!(>_<)!#" COLOR_CYAN "%s" COLOR_GREEN ">> " COLOR_RESET, cwd);
		fflush(stdout); // flush shell name fast  
		free(cwd); 

		size_t len = 0; 
		ssize_t nread = getline(&input, &len, stdin); // stdin == FILE stream
		if (nread == -1) {
			printf("ERROR: something went wrong\n");
			exit(EXIT_FAILURE); 
		}

		printf("nread: %ld\n", nread); // ssize_it should print with %ld

	       	if (input == NULL) {
			printf("Error: something went wrong\n");
			exit(EXIT_FAILURE); 
		} 

		char* commands[MAX_INPUT_SIZE]; 
		char* token = strtok(input, " \t\n"); // 공백, 스페이스, 줄바꿈 모두 delimiter로 삼도록 처리  
		
		int i = 0; 
		commands[i++] = token; 
		while (token != NULL) {
			printf("token: %s\n", token); 
			token = strtok(NULL, " \t\n"); 
			commands[i++] = token;  
		}

		printf("finish strtok\n"); 

		for(int i = 0; i < MAX_INPUT_SIZE; i++){
			char* token = commands[i]; 
			if (token == NULL) {
				break; 
			}
			printf("i: %d, token: %s\n", i, token);  
			if (token != NULL && (strcmp(token, "exit") == 0)) {
				printf("gentle exit\n");
				exit(EXIT_SUCCESS); 
			}
		}

		// 명령어 핸들링
		int ret = execute_command(commands); 
		if (ret == -1){
			printf("ERROR: execute_command\n");
			exit(EXIT_FAILURE); 
		}
	}

	free(input); 
	log_info("exit shell"); 
	return 0; 
}
