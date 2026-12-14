#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>

#include "cwd.h"

//char *getcwd(char *buf, size_t size)
char* get_cwd() {
	char* cwd = getcwd(NULL, 0); // 현재 경로를 가져옵니다.  
	if (cwd == NULL) {
		perror("getcwd"); 
		return NULL; 
	}

	return cwd; 
}
