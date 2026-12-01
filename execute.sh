#!/bin/bash 
export PATH="$PATH:$(pwd)" # ./ 없이도 실행할 수 있도록 환경변수에 추가합니다. 
gcc -Wall -Wextra shell.c commands/*.c -o boyshell

# source execute.sh로 실행해야 export PATH가 반영됩니다. 
