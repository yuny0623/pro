#ifndef IO_UTILS_H
#define IO_UTILS_H

#include <stddef.h> // size_t 

int write_all(int fd, const void* buf, size_t count); 

#endif 
