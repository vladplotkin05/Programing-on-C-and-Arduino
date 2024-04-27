CC=gcc
CFLAGS=-std=c11 -Wall -Werror -Wconversion
LDLIBS=-lm
OUTPUT= game
SOURCES= main.c container.c command.c backpack.c game.c parser.c room.c world.c item.c 

all: $(OUTPUT)

$(OUTPUT): main.o container.o command.o backpack.o game.o parser.o room.o world.o item.o 
	cppcheck --enable=performance,unusedFunction --error-exitcode=1 $(SOURCES)
	$(CC) $(CFLAGS) $^ $(LDLIBS) -o $@	

main.o: main.c	
	cppcheck --enable=performance,unusedFunction --error-exitcode=1 $(SOURCES)
	$(CC) $(CFLAGS) -c $^ $(LDLIBS) -o $@

container.o: container.c
	cppcheck --enable=performance,unusedFunction --error-exitcode=1 $(SOURCES)
	$(CC) $(CFLAGS) -c $^ $(LDLIBS) -o  $@

command.o: command.c 
	cppcheck --enable=performance,unusedFunction --error-exitcode=1 $(SOURCES)
	$(CC) $(CFLAGS) -c $^ $(LDLIBS) -o $@

backpack.o: backpack.c 
	cppcheck --enable=performance,unusedFunction --error-exitcode=1 $(SOURCES)
	$(CC) $(CFLAGS) -c $^ $(LDLIBS) -o $@
game.o: game.c	
	cppcheck --enable=performance,unusedFunction --error-exitcode=1 $(SOURCES)
	$(CC) $(CFLAGS) -c $^ $(LDLIBS) -o $@

parser.o: parser.c
	cppcheck --enable=performance,unusedFunction --error-exitcode=1 $(SOURCES)
	$(CC) $(CFLAGS) -c $^ $(LDLIBS) -o  $@

room.o: room.c 
	cppcheck --enable=performance,unusedFunction --error-exitcode=1 $(SOURCES)
	$(CC) $(CFLAGS) -c $^ $(LDLIBS) -o $@

world.o: world.c 
	cppcheck --enable=performance,unusedFunction --error-exitcode=1 $(SOURCES)
	$(CC) $(CFLAGS) -c $^ $(LDLIBS) -o $@

item.o: item.c 
	cppcheck --enable=performance,unusedFunction --error-exitcode=1 $(SOURCES)
	$(CC) $(CFLAGS) -c $^ $(LDLIBS) -o $@

clean:

	rm -rf *.o $(OUTPUT)

