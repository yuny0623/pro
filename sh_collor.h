#ifndef SH_COLLOR_H
#define SH_COLLOR_H 


/*
 * ANSI Escape Sequence를 이용한 터미널 출력 색상 정의
 *
 * 터미널은 특정 이스케이프 시퀀스를 해석하여 글자 색상 및 스타일을 변경한다.
 * 별도의 라이브러리 없이 printf()에서 문자열과 함께 사용할 수 있도록
 * 전처리기 매크로로 정의한다.
 *
 * 형식: \033[스타일;색상m
 *   \033 : ESC 문자 (8진수 033, 16진수 0x1B)
 *   [    : Control Sequence Introducer(CSI)의 일부
 *   1    : Bold 또는 밝게 표시
 *   31   : 빨간색 전경색
 *   m    : SGR(Select Graphic Rendition) 명령
 *
 * 사용 예시:
 *   printf(COLOR_RED "Error" COLOR_RESET "\n");
 *
 * 색상 설정은 이후 출력에도 유지되므로 COLOR_RESET으로 초기화한다.
 */

#define COLOR_RED     "\033[1;31m"
#define COLOR_GREEN   "\033[1;32m"
#define COLOR_YELLOW  "\033[1;33m"
#define COLOR_BLUE    "\033[1;34m"
#define COLOR_MAGENTA "\033[1;35m" 
#define COLOR_CYAN    "\033[1;36m"
#define COLOR_RESET   "\033[0m" // 종료 식별자 

#endif 
