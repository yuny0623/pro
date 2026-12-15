#include<stdio.h>

#include "echo.h"

int echo(const char* text) {
	if (text == NULL) {
		return -1; 
	}
	
	printf("%s\n", text); 
	fflush(stdout); 
	return 0; 
}
