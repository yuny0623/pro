#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>

//char *getcwd(char *buf, size_t size)
const char* get_cwd() {
	char* cwd = getcwd(NULL, 0); 
	if (cwd == NULL) {
		perror("getcwd"); 
		return NULL; 
	}

	return cwd; 
}
