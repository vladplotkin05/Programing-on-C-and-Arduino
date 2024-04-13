OUTPUT=bmp
CC=gcc
CFLAGS=--std=c11 -Werror -Wall
LDLIBS=-lm
SOURCES=main.c transformations.c bmp.c

all: codeanalysis $(OUTPUT)

codeanalysis: $(SOURCES)
  cppcheck --enable=unusedFunction --error-exitcode=1 $^

$(OUTPUT): main.o transformations.o bmp.o
  $(CC) $(CFLAGS) $^ $(LDLIBS) -o $@

main.o: main.c
  $(CC) $(CFLAGS) -c $< $(LDLIBS) -o $@

transformations.o: transformations.c
  $(CC) $(CFLAGS) -c $< $(LDLIBS) -o $@

bmp.o: bmp.o
  $(CC) $(CFLAGS) -c $< $(LDLIBS) -o $@

clean:
  @echo "Cleaning up..."
  rm -rf *.o $(OUTPUT)
