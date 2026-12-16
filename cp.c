
/*
 * cp a b 
 * copy a -> b 
 * 1. b가 없으면 생성한다. 
 * 2. a의 내용을 읽어서 그대로 b에 저장한다.
 * 3. 인자가 반드시 두 개여야한다. 
 * 4. a,b가 서로 같은 파일일 수 없음  
 * */

#include<stdio.h> // perror 
#include<fcntl.h> // open
#include<unistd.h> // read(), close() 
#include<stdlib.h>
#include<errno.h> // errno 
#include<stdbool.h> // bool type 
#include "cp.h" 
#include "io_utils.h"  

#define BUFFER_SIZE 4096 

bool validate_src_dest(const char* src, const char* dest) {
	if (src == dest) {
                fprintf(stderr, "cp: cannot copy to same file\n");
                return -1;
        }
        if (src == NULL || dest == NULL){
                fprintf(stderr, "cp: invalid src dest\n");
                return -1;
        }

	return 0; 
}

int copy(const char* src, const char* dest) {
	if (validate_src_dest(src, dest) < 0) {
		return -1; 
	} 

	int fd_src = open(src, O_RDONLY); 
	if (fd_src == -1) {
		perror("open"); 
		return -1; 
	}

	// 대상 파일은 없는 경우 생성하도록 합니다. 
	int fd_dest = open(dest, O_WRONLY | O_CREAT, 0644); 
       	if (fd_dest == -1) {
		perror("open"); 
		return -1; 
	}	

	char buffer[BUFFER_SIZE]; 
	ssize_t nread; 
	int ret = -1; 
	while(1) {
		nread = read(fd_src, buffer, sizeof(buffer)); 
		if (nread == -1) {
			// 인터럽트는 다시 읽기를 위해 continue 처리 
			if (errno == EINTR) {
				continue; 
			}
			goto cleanup; 
		}

		// EOF 처리 
		if (nread == 0) {
			break; 
		}

		int wret = write_all(fd_dest, buffer, nread); 
		if (wret == -1) {
			errno = EIO; 
			goto cleanup; 
		}
	}

	ret = 0; 

cleanup: {
	 	if (close(fd_src) < 0) {
			perror("close"); 
			ret = -1; 
		}
		if (close(fd_dest) < 0) {
			perror("close"); 
			ret = -1; 
		}
	 }

	fprintf(stdout, "cp success\n"); 
	return ret; 
}
