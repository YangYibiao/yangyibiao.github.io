calc: calc.o stack.o token.o
	clang -o calc calc.o stack.o token.o
calc.o: calc.c stack.h token.h
	clang -c calc.c
stack.o: stack.c stack.h
	clang -c stack.c
token.o: token.c token.h
	clang -c token.c
