lab3.exe: main.c queue.c queue.h parser.c parser.h sort.c sort.h file.h file.c
	gcc main.c queue.c parser.c sort.c file.c -o lab3.exe 