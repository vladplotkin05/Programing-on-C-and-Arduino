CC=gcc
CFLAGS=-std=c11 -Wall -Werror
LDLIBS=-lm
OUTPUT=ps1

.PHONY: test clean s

all: $(OUTPUT)
$(OUTPUT): main.o bmp.o playfair.o
	cppcheck --enable=performance,unusedFunction --error-exitcode=1 *.c
	$(CC) $(CFLAGS) $^ $(LDLIBS) -o $@
main.o: main.c
	$(CC) $(CFLAGS) -c $^ main.c $(LDLIBS) -o $@	
bmp.o: bmp.c
	$(CC) $(CFLAGS) -c $^ bmp.c $(LDLIBS) -o $@
playfair.o: playfair.c
	$(CC) $(CFLAGS) -c $^ $(LDLIBS) -o $@
tests: tests/test_reverse.c bmp.c 
	$(CC) $(CFLAGS) $^ $(LDLIBS) -o test_reverse 
clean:
	rm -rf *.o $(OUTPUT)		