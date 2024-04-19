OUTPUT=bmp
CC=gcc
CFLAGS=--std=c11 -Werror -Wall
LDLIBS=-lm
SOURCES=main.c transformations.c bmp.c

all:$(OUTPUT)


$(OUTPUT): main.o transformations.o bmp.o
	    cppcheck --enable=unusedFunction --error-exitcode=1 $(SOURCES)
	    $(CC) $(CFLAGS) $^ $(LDLIBS) -o $@

main.o: main.c
	$(CC) $(CFLAGS) -c $< $(LDLIBS) -o $@

transformations.o: transformations.c
	$(CC) $(CFLAGS) -c $< $(LDLIBS) -o $@

bmp.o: bmp.c
	$(CC) $(CFLAGS) -c $< $(LDLIBS) -o $@

clean:
	rm -rf *.o $(OUTPUT)


