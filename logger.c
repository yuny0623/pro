#include<stdlib.h>
#include<stdio.h> // fopen == 시스템 콜이 아니라 사용자 공간의 라이브러리 함수이고 입출력 스트림 (Stream)을 생성하는 C 표준 라이브러리임 
#include<string.h>		// strlen 

#include<fcntl.h>  // open(), O_APPEND 등 플래그 
#include<unistd.h> // write(), close()
#include<errno.h>  // errno 
#include<time.h>  // time(), localtime(), strftime()  

#include "logger.h"

#define LOGGER_FILE "./boyshell_history" 
#define LOGGER_FLUSH_THRESHOLD 100 

/*
 * TODO 추후에 이곳에서 user space buffering을 구현하여 syscall을 줄일 수 있도록 개선합니다. 
 *
 * 관련 Topic: Linux Buffered I/O와 데이터 영속성(Durability)
 *
 * write() 성공은 요청한 데이터가 커널에 전달되었음을 의미하며,
 * 물리적인 저장 장치에 기록되었음을 보장하지 않는다.
 *
 * 커널은 변경된 데이터를 Page Cache의 Dirty Page로 관리하고
 * 이후 Write-back을 통해 저장 장치에 반영할 수 있다.
 *
 * 이 과정에서 발생한 I/O 오류나 디스크 공간 부족은
 * 이후 write(), fsync(), close() 시점에 보고될 수 있다.
 *
 * 따라서 close()의 반환값도 검사해야 하며,
 * 데이터 영속성이 필요한 경우 close() 이전에 fsync()를 수행한다.
 *
 * Linux에서는 close() 실패 시 fd가 이미 해제되었을 수 있으므로
 * 무조건 재시도하지 않는다.
 */

// 에러 레벨 정의 
typedef enum { 
	DEBUG,
	INFO, 
	WARNING, 
	ERROR 
} LogLevel; // 익명 enum에 LOG_LEVEL이라는 type alias를 부여 

static int logger_file_fd = -1; 

// 이 프로젝트에서는 user space logger buffering을 직접 handling하기 위해서 fopen이 아니라 open (syscall)을 사용해서 진행합니다. 
void logger_init() {
	if (logger_file_fd != -1) {
		printf("logger already initiated\n"); 
		return; 
	}

	int fd = open(LOGGER_FILE, O_WRONLY |O_CREAT | O_APPEND, 0600);
      	if (fd == -1) {
		perror("open"); 
		return; 
	} 	
	
	logger_file_fd = fd; 
	printf("logger initiated\n"); 
	return; 
}

static void logger_write(LogLevel level, const char* message); 

void log_error(const char* message) {
	logger_write(ERROR, message); 
}

void log_info(const char* message) {
	logger_write(INFO, message); 
}

void log_warning(const char* message) {
	logger_write(WARNING, message); 
}

const char* get_log_lvl_string(LogLevel level){
	switch(level) {
		case DEBUG: return "[DEBUG]";
		case INFO: return "[INFO]"; 
		case WARNING: return "[WARNING]"; 
		case ERROR: return "[ERROR]"; 
		default: return "[INFP]"; 
	}
}

// 현재 시간을 format에 맞게 지정 
void get_timestamp_now(char timestamp[], size_t size){
	time_t now = time(NULL); // 현재 unix 시간 가져오기 
	struct tm* t = localtime(&now);  // 시스템의 로컬 시간대에 맞춰 struct tm으로 변환 
	if (t == NULL) {
		return; 
	}

	// format에 맞게 시간 formatting 
	strftime(timestamp, size, "%Y-%m-%d %H:%M:%S", t); 
}

// 내부에서만 사용하므로 static으로 사용합니다. 
static void logger_write(LogLevel level, const char* message){
	if (logger_file_fd == -1) {
		printf("no logger initiated\n"); 
		return;
	}

	char timestamp[32]; 
	get_timestamp_now(timestamp, sizeof(timestamp)); 
	const char* log_level = get_log_lvl_string(level); 

	char buffer[1024]; 
	int len = snprintf(buffer, sizeof(buffer), "%s %s: %s\n", 
			log_level,
			timestamp, 
			message); 
	if (len < 0) {
		printf("error snprintf"); 
		return; 
	}
 
	// TODO 추후에 Partial Write 처리를 아래에서 고려하도록 개선합니다. 
	// write (int __fd, const void *__buf, size_t __n) __wur
	ssize_t ret = write(logger_file_fd, buffer, (size_t) len); 
	if (ret == -1) {
		perror("write"); 
		return; 
	}
	return; 
}

void logger_close() {
	if (logger_file_fd == -1){
		printf("no logger fd to close\n"); 
		return; 
	}

	close(logger_file_fd); 
	return; 
}
