# 프로젝트 작업 계획  

1. 기본 명령어 구현 
2. Makdfile 정리 
3. 컴파일 경고 옵션 적용 
4. ASan, UBSan 적용 
5. 명령어별 쉘 테스트 스크립트 작성 
6. CI: GitHub Actions로 테스트 자동화
7. Valgrind로 메모리 및 FD 누수 검사 
8. 성능 측정 및 최적화 (strace, perf, 벤치마크)
9. 기술 문서 작성 (핵심 주제 4~6개로 작성)

그래서 아래처럼 결론 낼 수 있도록 
"GCC/Clang의 AddressSanitizer와 UndefinedBehaviorSanitizer를 활용하여 메모리 접근 오류 및 미정의 동작을 검증하고, GitHub Actions 기반의 빌드·회귀 테스트 자동화 환경을 구축함."

