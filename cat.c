#include<stdio.h>
#include<unistd.h> // read, write, close 
#include<errno.h>
#include<fcntl.h> // open 

#include "cat.h"

#define BUFFER_SIZE 4096 

int cat(const char* filename) { 
	printf("cat: %s\n", filename); 
	if (filename == NULL){
		printf("ERROR: no file: %s\n", filename); 
		return -1; 
	}

	int fd = open(filename, O_RDONLY); 
	if (fd == -1) {
		perror("open"); 
		return -1; 
	}

	char buffer[BUFFER_SIZE];
	ssize_t nread; 
	while ((nread = read(fd, buffer, sizeof(buffer))) > 0) {
		write(STDOUT_FILENO, buffer, nread); 
	}

	if (nread == -1) {
		perror("read"); 
		close(fd); 
		return -1; 
	}

	close(fd); 
	return 0; 
}


