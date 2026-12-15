#include <errno.h> // errno, EINTR, EIO
#include <unistd.h> // write(), ssize_t

#include "io_utils.h"

/* Partial Write 발생 시 남은 데이터를 반복 기록하여 데이터 유실을 방지한다. 
 *
 * 타입 관련
 * size_t  : 부호 없는 정수형 (unsigned), 데이터 크기 및 길이 표현
 * ssize_t : 부호 있는 정수형 (signed), I/O 처리 결과 및 오류 표현
 *
 * read(), write()는 요청 크기로 size_t를 사용하고,
 * 실패 시 -1을 반환해야 하므로 반환형으로 ssize_t를 사용한다.
 *
 * 주의: -1을 size_t에 저장하면 SIZE_MAX로 변환되므로
 * 반드시 오류 검사 후 size_t로 변환해야 한다.
 *
 * printf 형식 지정자: size_t(%zu), ssize_t(%zd)
 */
int write_all(int fd, const void *buf, size_t count) {
	const unsigned char *ptr =
	    buf; // 포인터 산술 연산을 위해 void* -> char*로 변환해야합니다.
	size_t written = 0;
	while (written < count) {
		ssize_t n = write(fd, ptr + written, count - written);
		if (n == -1) {
			if (errno == EINTR) {
				continue;
			}
			return -1;
		}

		// 기록할 데이터가 남았는데 0을 반환하면 무한 루프 방지를 위해 EIO로
		// 처리
		if (n == 0) {
			errno = EIO; // EIO --> Input/Output Error
			return -1;
		}

		written += (size_t) n;
	}

	return 0;
}
