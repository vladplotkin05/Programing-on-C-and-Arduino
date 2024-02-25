CC=gcc
CFLAGS=-std=c11 -Wall -Werror
LDLIBS=-lm
OUTPUT=ps1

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
clean:
	rm -rf *.o $(OUTPUT)		