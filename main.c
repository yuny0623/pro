#include<stdio.h> 
#include<stdlib.h> // atexit: int atexit(void (*func)(void));

#include "logger.h"
#include "shell.h"

int main() {
	logger_init();
	atexit(logger_close); 
	log_info("start shell");

	// 쉘 시작 
	shell_run(); 	

	log_info("end shell");
	return 0; 
}
