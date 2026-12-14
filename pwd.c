#include<stdio.h>

#include "cwd.h"
#include "logger.h"

void pwd() {
	char* cwd = cwd();
	if (cwd == NULL) {
		log_error("failed to get cwd"); 
		return; 
	}

	printf("%s", cwd);
	fflush(stdout); 
	return; 
}
