# README

## 실행 결과

## 1) count 모드
$ ./file_processor_svr
1번째 줄 처리중...
2번째 줄 처리중...
3번째 줄 처리중...

$ ./file_processor_clnt test.txt count
1번째 줄 전송중...
1번째 줄 결과: Line 1: 11 chars, 2 words
2번째 줄 전송중...
2번째 줄 결과: Line 2: 26 chars, 6 words
3번째 줄 전송중...
3번째 줄 결과: Line 3: 15 chars, 4 words
=== 처리 통계 ===
처리 모드: count
줄 수: 3줄
소요 시간: 0.00초

-----------------

## 2) upper 모드
$ ./file_processor_svr
1번째 줄 처리중...
2번째 줄 처리중...
3번째 줄 처리중...

$ ./file_processor_clnt test.txt upper
1번째 줄 전송중...
1번째 줄 결과: HELLO WORLD
2번째 줄 전송중...
2번째 줄 결과: THIS IS A SIMPLE TEST FILE
3번째 줄 전송중...
3번째 줄 결과: HAVE A NICE DAY
=== 처리 통계 ===
처리 모드: upper
줄 수: 3줄
소요 시간: 0.01초

-----------------

## 3) lower 모드
$ ./file_processor_svr
1번째 줄 처리중...
2번째 줄 처리중...
3번째 줄 처리중...

$ ./file_processor_clnt test.txt lower
1번째 줄 전송중...
1번째 줄 결과: hello world
2번째 줄 전송중...
2번째 줄 결과: this is a simple test file
3번째 줄 전송중...
3번째 줄 결과: have a nice day
=== 처리 통계 ===
처리 모드: lower
줄 수: 3줄
소요 시간: 0.00초

-----------------

## 4) reverse 모드
$ ./file_processor_svr
1번째 줄 처리중...
2번째 줄 처리중...
3번째 줄 처리중...

$ ./file_processor_clnt test.txt reverse
1번째 줄 전송중...
1번째 줄 결과: dlrow olleH
2번째 줄 전송중...
2번째 줄 결과: elif tset elpmis a si sihT
3번째 줄 전송중...
3번째 줄 결과: yad ecin a evaH
=== 처리 통계 ===
처리 모드: reverse
줄 수: 3줄
소요 시간: 0.00초

----------------