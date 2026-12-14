#include<stdlib.h>
#include<stdio.h> // fopen == 시스템 콜이 아니라 사용자 공간의 라이브러리 함수이고 입출력 스트림 (Stream)을 생성하는 C 표준 라이브러리임 
#include<string.h>		

#include<fcntl.h>  // open(), O_APPEND 등 플래그 
#include<unistd.h> // write(), close()
#include<errno.h>  // errno 

#include "logger.h"

#define LOGGER_FILE "./boyshell_history" 
#define LOGGER_FLUSH_THRESHOLD 100 

// 에러 레벨 정의 
typedef enum { 
	DEBUG,
	INFO, 
	WARNING, 
	ERROR 
} LOG_LEVEL; 

static int logger_file_fd = -1; 

// 이 프로젝트에서는 user space logger buffering을 직접 handling하기 위해서 fopen이 아니라 open (syscall)을 사용해서 진행합니다. 
int logger_init() {
	if (logger_file_fd != -1) {
		printf("logger already initiated\n"); 
		return -1; 
	}

	int fd = open(LOGGER_FILE, O_WRONLY |O_CREAT, O_APPEND, 0600);
      	if (fd == -1) {
		perror("open"); 
		return -1; 
	} 	
	
	logger_file_fd = fd; 
	printf("logger initiated\n"); 
	return 0; 
}

int logger_write(const char* level, const char* message){
	if (logger_file_fd == -1) {
		printf("no logger initiated\n"); 
		return -1;
	}

	size_t message_size = strlen(message); 
	// write (int __fd, const void *__buf, size_t __n) __wur
	ssize_t ret = write(logger_file_fd, message, message_size); 
	if (ret == -1) {
		perror("write"); 
		return -1; 
	}
	return 0; 
}

int logger_close() {
	if (logger_file_fd == -1){
		printf("no logger fd to close\n"); 
		return -1; 
	}

	close(logger_file_fd); 
	return 0; 
}
