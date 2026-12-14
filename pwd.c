#include<stdio.h>
#include<stdlib.h> // free 

#include "cwd.h"
#include "logger.h"
#include "pwd.h"

void pwd() {
	char* cwd = get_cwd();
	if (cwd == NULL) {
		log_error("failed to get cwd"); 
		return; 
	}

	printf("%s", cwd);
	fflush(stdout);
       	free(cwd); 	
	return; 
}
