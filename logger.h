#ifndef LOGGER_H
#define LOGGER_H 

int logger_init(); 
int logger_write(const char* level, const char* message); 
int logger_close(); 

#endif 
