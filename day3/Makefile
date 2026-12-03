all: 1.out 2.out 2aiopt.out
1.out: 1.c
	gcc 1.c -o 1.out -O3
2.out: 2.c
	gcc 2.c -o 2.out -O3
2aiopt.out: 2aiopt.c
	gcc 2aiopt.c -O2 -march=native -o 2aiopt.out
