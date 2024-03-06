CC=gcc
CFLAGS=-std=c11 -Wall -Werror
LDLIBS=-lm
OUTPUT=ps1
SOURCES= main.c bmp.c playfair.c

all: $(OUTPUT)

$(OUTPUT): main.o bmp.o playfair.o
	cppcheck --enable=performance,unusedFunction --error-exitcode=1 $(SOURCES)
	$(CC) $(CFLAGS) $^ $(LDLIBS) -o $@	

main.o: main.c	
	$(CC) $(CFLAGS) -c $^ $(LDLIBS) -o $@

bmp.o: bmp.c
	$(CC) $(CFLAGS) -c $^ $(LDLIBS) -o  $@

playfair.o: playfair.c 
	$(CC) $(CFLAGS) -c $^ $(LDLIBS) -o $@
clean:
	rm -rf *.o $(OUTPUT)

push:
	astyle --mode=c --indent=spaces=4 *c
	git commit -am"refaktoring"
	git push