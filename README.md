# lightweight toon shell 
개인 미니쉘 프로젝트 

## 설명 
구동 가능한 작은 쉘 명령어를 구현합니다. 

# 실행 
- gcc -Wall -Wextra *.c -o boyshell 
: -Wall: 컴파일러 경고 활성화 
: -Wextra: 컴파일러 경고 활성화 

# 구현할 shell command 
1. pwd: getcwd(): 현재 작업 디렉토리 
2. mkdir: mkdir() : 디렉토리 생성, umask 
3. cd: chdir() : 프로세스의 작업 디렉터리 
4. touch: open(), utimensat() : 파일 생성과 시간 속성 
5. rmdir: rmdir(): 빈 디렉토리 삭제 
6. rm: unlink(): 파일과 inode 관계 
7. mv: rename(): 파일 이름 변경 및 이동  
8. cp: open(), read(), write() : 버퍼링, 파일 복사 
