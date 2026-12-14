#include<stdio.h>
#include<stdlib.h> // malloc 
#include<dirent.h> // opendir, readdir, closedir, DT_REG, DT_DIR, DT_LINK...  
#include<limits.h> // UCHAR_MAX 
#include<stdbool.h> // bool 타입을 사용하기 위해서 
#include<string.h> // strlen 
#include<errno.h> // errno, perror 

#include "ls.h"

typedef enum {
	LS_UNKNOWN = 0, 
	LS_ALL,  	// 숨김 파일까지 모두  
	LS_LIST, 	// 세부 사항까지 모두 
} LsOption; 


#define MAX_LS_OPTION_LIMIT 10 // ls 옵션 최대 수치 

// LOOKUP TABLE 
static const LsOption optMap[UCHAR_MAX + 1] = {
	['a'] = LS_ALL, 
	['l'] = LS_LIST 
}; 

static LsOption get_option(const char ch) {
	return optMap[(unsigned char) ch]; 
}

// 옵션을 검증, 이상있을 경우 -1 리턴 
static int validate_option(const char* option) {
	if (option == NULL || option[0] != '-' || option[1] == '\0') {
		return -1; 
	}

	if(strlen(option) <= 1) {
		printf("invalid form of ls option: %s\n", option); 
		return -1;  
	}

	for(size_t i = 1; option[i] != '\0'; i++) {
		if (i > MAX_LS_OPTION_LIMIT) {
			return -1; 
		}

		char opt = option[i]; 
		printf("i: %ld, opt: %c \n", i, opt); 
		LsOption lop = get_option(opt); 
		if (lop == LS_UNKNOWN){
			printf("invalid form of ls option: %s\n", option); 
			return -1; 
		}
	}

	return 0; 
}

// 파일 정보 
typedef struct {
	unsigned long ino; 
	int type; 
	char* name; 
	int isHidden; // 숨김 파일 여부 
} LsFileInfo; 

static size_t get_options(const char* option, LsOption opts[]) {
	printf("get_options\n"); 
	size_t count = 0; // 전달받은 옵션의 개수 
	
	if (option == NULL) {
		return 0; 
	}

	for(size_t i = 1; option[i] != '\0'; i++) {
		opts[count++] = get_option(option[i]); 
	}

	return count; 
} 

// 해당 옵션을 가지고 있는지 체크 
bool has_option(const LsOption* options, size_t length, LsOption option) {
	for (size_t i = 0; i < length; i++) {
		if (options[i] == option) {
			return true; 
		}
	}

	return false; 
}

// dirent 파일 타입에 따라 어떤 파일인지 분기 
static const char* get_file_type(int type) {
	switch(type) {
		case DT_REG: return "file"; 
		case DT_DIR: return "directory"; 
		case DT_LNK: return "symlink"; 
		case DT_FIFO: return "fifo"; 
		case DT_CHR: return "char device"; 
		case DT_BLK: return "block device"; 
		case DT_SOCK: return "socket"; 
		default: return "unknown"; 
	}
}

int ls(const char* option) {
	printf("ls option: %s\n", option); 
	if (option != NULL) {
		int result = validate_option(option); 
		if (result == -1) {
			printf("invalid options:%s\n", option); 
			return -1; 
		}
	}

	LsOption options[MAX_LS_OPTION_LIMIT]; 
	size_t count = get_options(option, options); // 전달받은 옵션 추출 
	printf("ls count: %ld\n", count); 
	DIR *dir = opendir("."); // 최소 기능으로 현재 경로에서 ls하는 것으로 개발 
	if (dir == NULL) {
		perror("opendir"); 
		return -1; 
	}

	struct dirent* entry; // struct dirent:디렉터리 내부에 존재하는 하나의 엔트리에 대한 정보를 담고 있는 구조체  
	LsFileInfo fileinf[1024];
	size_t file_count = 0; 
	int result = 0; 
	while(1) {
		errno = 0; 
		entry = readdir(dir); 
		if (entry == NULL) {
			if (errno != 0) {
				perror("readdir"); 
				result = -1; 
			}
			// 에러 없는 경우 readdir == NULL이므로 더 이상 읽을 파일이 없으므로 여기서 loop 탈출합니다. 
			break; 
		}

                // {0}은 모든 멤버를 0이나 널 포인터로 추기화해줍니다. 		
		LsFileInfo current = {0};  

		// 숨김 파일에 대한 처리 
		if (entry->d_name[0] == '.') {  
		 	if (!has_option(options, count, LS_ALL)) {
				continue;   
			}
			current.isHidden = true; 
		}
		
		current.ino = entry->d_ino; 
		current.type = entry->d_type;
		current.name = strdup(entry->d_name); // strdup -> String Duplicate의 약자로 문자열을 새로운 메모리 공간에 복제하는 함수임. readdir에서 읽어온 파일 네임이 다음번 readdir때 덮어씌워질 수 있기 때문에 strdup으로 따로 문자열을 할당해서 사용해야합니다.  
		if (current.name == NULL){
			perror("strdup"); 
			result = -1; 
			break; 
		}

		fileinf[file_count++] = current;  
	}

	if (result == -1) {
		return -1; 
	}

	if (has_option(options, count, LS_LIST)) {
		printf("%-5s %-12s %-12s %-12s %-8s %s\n", 
				"INDEX", 
				"INODE", 
				"FTYPE", 
				"TYPE", 
				"HIDDEN", 
				"NAME"); 
	}
	// 파일 정보 모두 출력  
	for (size_t i = 0; i < file_count; i++) {
		LsFileInfo inf = fileinf[i];
		if (!has_option(options, count, LS_LIST)){
			printf("%s ", inf.name); 
		} else {
			// unsigned long ->%lu 
			printf("%-5zu %-12lu %-12s %-12d %-8s %s\n",
					i,
					inf.ino,
					get_file_type(inf.type), 
					inf.type, 
					inf.isHidden ? "yes" : "no", 
					inf.name); 
		}
	}

	// 동적 할당한 문자열 해제 
	for(size_t i = 0; i < file_count; i++) {
		free(fileinf[i].name); 
	}

	closedir(dir);
	return 1;
}
