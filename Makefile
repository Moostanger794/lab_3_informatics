.PHONY: all

all: lab3.exe generator.exe benchmark.exe

lab3.exe: main.c queue.c parser.c sort.c file.c queue.h parser.h sort.h file.h
	gcc main.c queue.c parser.c sort.c file.c -o lab3.exe

generator.exe: generator.c
	gcc generator.c -o generator.exe

benchmark.exe: benchmark.c queue.c sort.c queue.h sort.h
	gcc benchmark.c queue.c sort.c -o benchmark.exe
