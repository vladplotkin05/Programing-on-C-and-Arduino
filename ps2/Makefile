CC=gcc
CFLAGS=-std=c11 -Wall -Werror 
LDLIBS=-lm -lncursesw
OUTPUT= game
SOURCES= main.c k.c hof.c ui.c

all: $(OUTPUT)

$(OUTPUT): main.o bmp.o playfair.o
	cppcheck --enable=performance,unusedFunction --error-exitcode=1 $(SOURCES)
	$(CC) $(CFLAGS) $^ $(LDLIBS) -o $@	

main.o: main.c	
	cppcheck --enable=performance,unusedFunction --error-exitcode=1 $(SOURCES)
	$(CC) $(CFLAGS) -c $^ $(LDLIBS) -o $@

k.o: .c
	cppcheck --enable=performance,unusedFunction --error-exitcode=1 $(SOURCES)
	$(CC) $(CFLAGS) -c $^ $(LDLIBS) -o  $@

hof.o: hof.c 
	cppcheck --enable=performance,unusedFunction --error-exitcode=1 $(SOURCES)
	$(CC) $(CFLAGS) -c $^ $(LDLIBS) -o $@

ui.o: ui.c 
	cppcheck --enable=performance,unusedFunction --error-exitcode=1 $(SOURCES)
	$(CC) $(CFLAGS) -c $^ $(LDLIBS) -o $@
clean:

	rm -rf *.o $(OUTPUT)

