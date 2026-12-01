#include<stdio.h>  // getline 
#include<stdlib.h> // EXIT_SUCCESS, EXIT_FAILURE
#include<string.h> // strtok 
#include<sys/types.h> // pid_t 
#include<sys/wait.h> // waitpid() 
#include<errno.h> // errno, EINTR 
#include<unistd.h> // fork(), execvp(), _exit() 

#include "sh_collor.h"
#include "commands/commander.h"

int MAX_INPUT_SIZE = 64; 

int main(int argc, char* argv[]) {
	printf("%d\n", argc);
	printf("%s\n", argv[0]); 

	while(1) {
		printf(COLOR_BLUE "boyshell" COLOR_GREEN ">> " COLOR_RESET);
		fflush(stdout); // flush shell name fast  
		
		char* input = NULL;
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
			token = strtok(NULL, " "); 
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

	printf("exit here\n"); 
	return 0; 
}
