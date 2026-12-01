#include<stdio.h>
#include<dirent.h> // opendir, readdir, closedir 

#include "ls.h"

int ls() {
	printf("ls\n");

	DIR *dir = opendir("."); // 최소 기능으로 현재 경로에서 ls하는 것으로 개발 
	if (dir == NULL) {
		perror("opendir"); 
		return -1; 
	}

	struct dirent* entry; // struct dirent:디렉터리 내부에 존재하는 하나의 엔트리에 대한 정보를 담고 있는 구조체  
	
	while((entry = readdir(dir)) != NULL) {
	
		if (entry->d_name[0] == '.') { // 숨김 파일은 초기 버전에서 제외 
			continue;
		}

		printf("d_ino: %ld, d_type: %d, d_name: %s\n", entry->d_ino, entry->d_type, entry->d_name); 
	}

	closedir(dir); 
	return 1;
}
