#include<stdio.h>  // perror 
#include<unistd.h> // read, write, close, STDOUT_FILENO 
#include<errno.h> // errno 
#include<fcntl.h> // open 

#include "cat.h"
#include "io_utils.h"

#define BUFFER_SIZE 4096 

/*
 * write하는 경우 Partial Write에 대한 고려 필요합니다. 
 * 
 * why?
 * ssize_t write(int fd, const void* buf, size_t count); 해당 함수에서 
 * 반환 값이 항상 count와 같지 않을 수 있다. 즉 일부만 기록하는 Partial Write 
 * 또는 Short Write 현상이 발생할 수 있음. 이때 프로그램이 아무런 오류도 출력하지 
 * 않으므로 Silent Data Loss임 
 * ==> system programming에서는 I/O 시스템 콜에 전달한 바이트 수는 요청량이며, 실제 처리량은 반드시 반환값을 통해 확인해야한다. 
 * */

int cat(const char* filename) { 
	if (filename == NULL){
		fprintf(stderr, "cat: no filename\n"); 
		return -1; 
	}
	fprintf(stderr, "cat: %s\n", filename); 

	int fd = open(filename, O_RDONLY); 
	if (fd == -1) {
		perror("open"); 
		return -1; 
	}

	char buffer[BUFFER_SIZE];
	ssize_t nread; 
	int ret =  -1;

       	// read인 경우도 EINTR 처리가 필요합니다. 	
	while (1) { 
		nread = read(fd, buffer, sizeof(buffer));
		if (nread < 0) {
			if (errno == EINTR) {
				continue; 
			}
			perror("read"); 
			goto cleanup; 
		}

		// EOF 처리 
		if (nread == 0) {
			break; 
		}

		// partial write 발생 시 write재시도를 위한 io 유틸을 사용 
       		if (write_all(STDOUT_FILENO, buffer, (size_t) nread) < 0) {
			perror("write");  
			goto cleanup;  
		}	       
	}

	ret = 0; 

cleanup: 
	if (close(fd) < 0) {
		perror("close"); 
		ret = -1; 
	}

	return ret; 
}


