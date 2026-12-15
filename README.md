# lightweight toon shell 
개인 미니쉘 프로젝트 

## 설명 
구동 가능한 작은 쉘 명령어를 구현합니다. 

# 컴파일 
- gcc -Wall -Wextra *.c -o boyshell 
: -Wall: 컴파일러 경고 활성화 
: -Wextra: 컴파일러 경고 활성화 

# 포매팅 
sudo apt install clang-format 
clang-format -i io_utils.c 
포맷 변경 필요 시 .clang-format 파일 수정하시면 됩니다.  

# 구현할 shell command 
1. pwd: getcwd(): 현재 작업 디렉토리 
2. mkdir: mkdir() : 디렉토리 생성, umask 
3. cd: chdir() : 프로세스의 작업 디렉터리 
4. touch: open(), utimensat() : 파일 생성과 시간 속성 
5. rmdir: rmdir(): 빈 디렉토리 삭제 
6. rm: unlink(): 파일과 inode 관계 
7. mv: rename(): 파일 이름 변경 및 이동  
8. cp: open(), read(), write() : 버퍼링, 파일 복사 

## 구현 계획 — 백그라운드 실행과 작업 제어

명령어 끝에 `&`를 붙이면 셸은 작업이 끝날 때까지 기다리지 않고 다음 입력을 받는다.
예를 들어 `sleep 10`은 10초 뒤에 프롬프트가 돌아오지만, `sleep 10 &`은 대기 중에도 `pwd`를 실행할 수 있다.

### 목표 동작 예시

```text
boyshell >> sleep 10 &
[1] 12345
boyshell >> pwd
/home/razelo/boy/pro
boyshell >> jobs
[1] Running  sleep 10
```

`[1]`은 셸이 부여한 작업 번호이고, `12345`는 이 예시에서 실행한 자식 프로세스의 PID다.

### 구현 순서

- [ ] `sleep`을 구현해 실행 시간과 프롬프트가 돌아오는 시점을 확인한다.
- [ ] `fork()`로 자식 프로세스에서 `sleep`을 실행하고, 포그라운드에서는 부모가 `waitpid()`로 기다린다.
- [ ] 명령어 끝의 `&`를 인자에서 제외하고 백그라운드 작업으로 등록한다.
- [ ] `SIGCHLD` 알림과 `waitpid()`의 `WNOHANG` 옵션으로 종료된 자식의 상태를 회수해 좀비 프로세스가 남지 않게 한다.
- [ ] `jobs`로 작업 번호, 명령어, 상태(Running, Stopped, Done)를 표시한다.
- [ ] `setpgid()`와 `tcsetpgrp()`로 터미널의 포그라운드 작업을 관리한다. Ctrl+C로 해당 작업을 종료하거나 Ctrl+Z로 일시 정지한 뒤 셸이 터미널 제어권을 되찾도록 한다.
- [ ] `fg`와 `bg`로 정지된 작업을 포그라운드나 백그라운드에서 재개하고, `kill`로 시그널을 보낸다.
